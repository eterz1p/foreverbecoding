(defvar *FILES* '())

; ctrl + c / ctrl + k = COMPILE
(defun display-welcome-message (name)
    (format t "Welcome to ~A!~%" name))

(defun dz-add-object(path)
  (push (list :path path) *FILES*))










;M-p → previous REPL input
;M-n → next REPL input
;
;(defun run-app ()
;  (loop
;    (format t "~%Menu:~%1. Option A~%2. Option B~%3. Quit~%> ")
;    (let ((choice (read-line)))
;      (cond
;        ((string= choice "1") (do-option-a))
;        ((string= choice "2") (do-option-b))
;        ((string= choice "3") (return))
;        (t (format t "Invalid choice~%"))))))

;  (format t "Welcome to ~A~%" prog-name))
;
;~A - print anything (like %s in C)
;~D - print decimal integer
;~F - print floating point
;~% - newline (like \n)
;~~ - literal tilde ~

