package main

import (
	"fmt"
	"log"
	"net/http"
	"os"
)

type Page struct {
	Title string
	Body  []byte
}

type PageHtml struct {
	Name string
	Body []byte
}

func (p *Page) save() error {
	filename := p.Title + ".txt"
	return os.WriteFile(filename, p.Body, 0600)
}

func loadPage(title string) (*Page, error) {
	filename := title + ".txt"
	body, err := os.ReadFile(filename)
	if err != nil {
		return nil, err
	}
	return &Page{Title: title, Body: body}, nil
}

// func handler(w http.ResponseWriter, r *http.Request, html string) {
// 	fmt.Fprintf(w, html)
// 	// fmt.Fprintf(w, "Hi there, I love %s!", r.URL.Path[1:])
// }

func loadPageHtml(name string) (*PageHtml, error) {
	var htmlname string = name + ".html"
	body, err := os.ReadFile(htmlname)
	if err != nil {
		return nil, err
	}
	return &PageHtml{Body: body}, nil
}

var html_files = []string{"index", "index_2"}

func loadHtmlToMemory() ([]PageHtml, error) {
	pages := make([]PageHtml, len(html_files))

	for i := 0; i < len(html_files); i++ {
		html := html_files[i] + ".html"
		body, err := os.ReadFile(html)
		if err != nil {
			return nil, err
		}
		pages[i].Name = html_files[i]
		pages[i].Body = body
	}

	return pages, nil
}
func loadPageToStack(name string) (PageHtml, error) {
	var htmlname string = name + ".html"
	body, err := os.ReadFile(htmlname)
	if err != nil {
		return PageHtml{}, err
	}
	return PageHtml{Body: body}, nil
}

func myHandler(html string) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		if r.URL.Path != "/" && html == html_files[0] {
			http.Redirect(w, r, "https://www.google.pl", 303)
			return
		}
		// normal page serving
		page, err := loadPageToStack(html)
		if err != nil {
			w.Write([]byte(ErrorHTML))
			return
		}
		w.Write(page.Body)
	}
}

func main() {
	http.HandleFunc("/", myHandler(html_files[0]))
	http.HandleFunc("/hejka", myHandler(html_files[1]))

	defer fmt.Println("HEHE")

	http.HandleFunc("/notfound", myHandler(ErrorHTML))

	log.Fatal(http.ListenAndServe(":8080", nil))
}
