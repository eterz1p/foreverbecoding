(defstruct tag
  type
  file
  line)

(let ((file (open "hello.cl")))
    (format t "~a~%" (read-byte file))
    (close file))

