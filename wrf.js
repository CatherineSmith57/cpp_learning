// file_writer.js (带记忆功能的文件生成器)
import OpenAI from 'openai';
import fs from 'fs'; // 这就是“手”，用来操作文件
import readline from 'readline';

const openai = new OpenAI({
    baseURL: 'https://api.deepseek.com',
    apiKey: process.env.DEEPSEEK_API_KEY,
});

const conversationHistory = [
    { role: "system", content: "You are a helpful assistant." }
];

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
});

async function chat(userInput) {
    conversationHistory.push({ role: "user", content: userInput });
    
    console.log("🤔 AI 正在思考...");
    const completion = await openai.chat.completions.create({
        messages: conversationHistory,
        model: "deepseek-chat",
    });
    const botMessage = completion.choices[0].message.content;
    
    // 核心逻辑在这里！
    // 如果AI回复中包含代码块，就自动提取并保存为文件
    const codeBlockRegex = /```(\w+)\n([\s\S]*?)```/;
    const match = botMessage.match(codeBlockRegex);
    
    if (match) {
        const language = match[1]; // 比如 "c" 或 "python"
        const code = match[2];
        const fileName = `generated_code.${language}`;
        
        fs.writeFileSync(fileName, code);
        console.log(`🤖 AI: (已将代码保存到 ${fileName})`);
        console.log(`💡 主回复: ${botMessage.replace(codeBlockRegex, '')}`);
    } else {
        console.log(`🤖 AI: ${botMessage}`);
    }
    
    conversationHistory.push({ role: "assistant", content: botMessage });
    promptUser();
}

function promptUser() {
    rl.question('\n你: ', (input) => {
        if (input.toLowerCase() === 'exit') {
            console.log('对话结束，所有文件已保存。');
            rl.close();
            return;
        }
        chat(input);
    });
}

console.log('🧠 记忆已开启！AI能自动帮你保存代码文件。（输入exit退出）');
promptUser();