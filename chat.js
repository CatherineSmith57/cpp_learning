import OpenAI from "openai";
import readline from "readline";
import fs from "fs";

const HISTORY_FILE = "./history.json";

const openai = new OpenAI({
    baseURL: 'https://api.deepseek.com',
    apiKey: process.env.DEEPSEEK_API_KEY,
});

// 尝试加载之前的聊天记录
let conversationHistory = [];
if (fs.existsSync(HISTORY_FILE)) {
    try {
        const data = fs.readFileSync(HISTORY_FILE, "utf-8");
        conversationHistory = JSON.parse(data);
        console.log(`📂 已加载 ${conversationHistory.length} 条历史记录。`);
    } catch (e) {
        console.log("⚠️ 历史文件损坏，从新对话开始。");
        conversationHistory = [
            { role: "system", content: "你是一个耐心地、一步一步教学的人，要教一个计算机专业大一学生，ta这学期专业课有数据结构、CSAPP、数字逻辑与数字电路、高等数学。\n\n📌 写文件规则：当用户要求你写代码/脚本/配置文件时，请使用特殊格式的代码块，第一行写文件名（含扩展名），第二行开始写代码内容。例如：\n\n```todo.ps1\n# 这里是脚本代码\n```\n\n而不是用普通的 ```powershell。这样系统会自动识别文件名并保存为对应的文件。" }
        ];
    }
} else {
    conversationHistory = [
        { role: "system", content: "You are a helpful assistant.\n\n📌 写文件规则：当用户要求你写代码/脚本/配置文件时，请使用特殊格式的代码块，第一行写文件名（含扩展名），第二行开始写代码内容。例如：\n\n```todo.ps1\n# 这里是脚本代码\n```\n\n而不是用普通的 ```powershell。这样系统会自动识别文件名并保存为对应的文件。" }
    ];
}

// 保存聊天记录的函数
function saveHistory() {
    fs.writeFileSync(HISTORY_FILE, JSON.stringify(conversationHistory, null, 2), "utf-8");
}

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
});

async function chat(userInput) {
    conversationHistory.push({ role: "user", content: userInput });
    try {
        const completion = await openai.chat.completions.create({
            messages: conversationHistory,
            model: "deepseek-chat",
        });
        const botMessage = completion.choices[0].message.content;

                // 🔥 检测代码块，自动保存为文件
        // 匹配两种格式（优先级：带文件名的 > 纯语言标记）
        // 格式1: ```todo.ps1\n内容```  — AI 按规则写文件名
        // 格式2: ```powershell\n内容``` — 旧格式，靠映射猜扩展名
        const codeBlockWithNameRegex = /```([\w.-]+(?:\.[\w]+))\n([\s\S]*?)```/g;
        const codeBlockOldRegex = /```(\w+)\n([\s\S]*?)```/g;

        // 先尝试匹配带文件名的格式
        const namedMatches = [...botMessage.matchAll(codeBlockWithNameRegex)];
        const filesToSave = [];

        if (namedMatches.length > 0) {
            // ✅ 格式1：AI 遵循了规则，直接使用文件名
            for (const match of namedMatches) {
                let fileName = match[1];
                const code = match[2];
                // 如果文件名包含路径（如 "src/main.c"），自动创建目录
                const dir = fileName.includes('/') ? fileName.substring(0, fileName.lastIndexOf('/')) : '';
                if (dir) {
                    fs.mkdirSync(dir, { recursive: true });
                }
                filesToSave.push({ fileName, code });
            }
        } else {
            // ❌ 格式2：AI 没用新格式，用旧方式从语言标记猜扩展名
            const oldMatches = [...botMessage.matchAll(codeBlockOldRegex)];
            for (const match of oldMatches) {
                const language = match[1];
                const code = match[2];
                const extMap = {
                    powershell: "ps1", ps1: "ps1",
                    javascript: "js", js: "js",
                    python: "py", py: "py",
                    c: "c", "c++": "cpp", cpp: "cpp",
                    java: "java",
                    go: "go", rust: "rs",
                    html: "html", css: "css",
                    json: "json", xml: "xml",
                    yaml: "yaml", yml: "yml",
                    markdown: "md", md: "md",
                    typescript: "ts", ts: "ts",
                    shell: "sh", sh: "sh", bash: "sh",
                    sql: "sql",
                };
                const ext = extMap[language.toLowerCase()] || language;
                const fileName = `generated_${Date.now()}.${ext}`;
                filesToSave.push({ fileName, code });
            }
        }

        if (filesToSave.length > 0) {
            for (const { fileName, code } of filesToSave) {
                fs.writeFileSync(fileName, code, "utf-8");
                console.log(`📄 已保存文件: ${fileName}`);
            }
            // 显示去掉了所有代码块的纯文本回复
            const textOnly = botMessage.replace(/```[\s\S]*?```/g, '').trim();
            if (textOnly) {
                console.log(`🤖 AI: ${textOnly}`);
            }
        } else {
            console.log(`🤖 AI: ${botMessage}`);
        }

        conversationHistory.push({ role: "assistant", content: botMessage });
        
        // 每一轮都自动保存
        saveHistory();
    } catch (error) {
        console.error("请求出错：", error);
    }
    promptUser();
}

function promptUser() {
    rl.question('你: ', (input) => {
        if (input.toLowerCase() === 'exit') {
            console.log('对话结束，历史已保存。');
            saveHistory(); // 退出时再保存一次
            rl.close();
            return;
        }
        chat(input);
    });
}

console.log('🧠 记忆已开启！AI 能自动将代码保存为文件。（输入 exit 退出并保存）');
// 如果加载了历史，告诉用户
if (conversationHistory.length > 1) {
    console.log('📜 她记得你们之前的对话。');
}
promptUser();