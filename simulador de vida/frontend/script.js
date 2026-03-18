const API_URL = "http://localhost:8080/api";

async function atualizarTela(endpoint = "status") {
    try {
        const response = await fetch(`${API_URL}/${endpoint}`);
        
        if (!response.ok) throw new Error("Erro na resposta do servidor");

        const data = await response.json();

        // Atualiza os valores na tela
        document.getElementById("idade").innerText = data.idade;
        document.getElementById("salario").innerText = data.salario;
        document.getElementById("despesas").innerText = data.despesas;
        document.getElementById("felicidade").innerText = data.felicidade;
        document.getElementById("mensagem").innerText = data.mensagem;
        
        const dinheiroEl = document.getElementById("dinheiro");
        dinheiroEl.innerText = data.dinheiro;
        dinheiroEl.style.color = data.dinheiro < 0 ? "#ef4444" : "#4ade80";

        // Lógica para mostrar/esconder painel da imobiliária (opcional)
        if (data.tem_casa) {
            document.getElementById("opcoes-casa").style.display = "none";
            document.getElementById("gestao-casa").style.display = "block";
        }

    } catch (error) {
        document.getElementById("mensagem").innerText = "⚠️ Erro ao conectar com o servidor C. Verifique o terminal!";
        console.error(error);
    }
}

// Esta função agora lida com os dois nomes usados no seu HTML
function acao(tipo) {
    atualizarTela(tipo);
}

function fazerAcao(tipo) {
    atualizarTela(tipo);
}

window.onload = () => atualizarTela();