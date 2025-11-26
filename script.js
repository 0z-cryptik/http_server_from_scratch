const my_form = document.getElementsByTagName("form")[0];

my_form.addEventListener("submit", async (e) => {
  e.preventDefault();

  try {
    const response = await fetch("http://localhost:8080", {
      method: "POST",
      body: new FormData(e.target).get("message")
    });
    const text = await response.text();
    console.log(`SERVER RESPONSE: ${text}`);
  } catch (e) {
    console.error(e);
  }
});
