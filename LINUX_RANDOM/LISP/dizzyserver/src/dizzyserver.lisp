;; DEPS

(ql:quickload "usocket")
(ql:quickload "bt-semaphore")
(ql:quickload "local-time")

;; GLOBALS

(defstruct server-struct 
  (listener-socket nil)
  (ip "127.0.0.1") ; Local/loopback address.
  (port 8888)
  (running-p nil))

(defvar *dz-server* nil)
(defvar *dz-main-thread* nil)

(defparameter *http-initial* "GET /path/to/file/index.html HTTP/1.0")
(defparameter *http-not-found* "HTTP/1.0 404 Not Found")

;; FUNCTIONS

(defun dz-run (ip port)
  (format t "Starting server on ~a:~a~%" ip port)
  (setf *dz-server* (make-server-struct :listener-socket (usocket:socket-listen ip port) :ip ip :port port :running-p t))
  (setf *dz-main-thread* (bt:make-thread #'main-loop :name "dz-main-thrd")))

;; #'function-name => pass function by name () calls it !!!

(defun dz-shutdown ()
  (when *dz-server*
    (format t "Closing server on ~a:~a~%" (server-struct-ip *dz-server*) (server-struct-port *dz-server*))
    (usocket:socket-close (server-struct-listener-socket *dz-server*))
    (setf (server-struct-running-p *dz-server*) nil)
    (bt:join-thread *dz-main-thread*)
    (setf *dz-main-thread* nil)
    (setf *dz-server* nil)))

(defun dump-threads-status ()
  (let*
      ((curr-thread (bt:current-thread))
       (curr-thread-name (bt:thread-name curr-thread))
       (all-threads (bt:all-threads)))
    (format t "Current thread: ~a~%" curr-thread)
    (format t "Current thread name: ~a~%" curr-thread-name)
    (format t "All threads: ~a~%" all-threads))
  nil)
    
(defun server-thread-fn ()
  (loop
    (format t "Waiting for connection...~%")
    (let ((connection (usocket:socket-accept (server-struct-listener-socket *dz-server*) :element-type 'character)))
      (format t "Connection made!~%")
      (unwind-protect
           (progn
             (format (usocket:socket-stream connection)
                     "Hello there!")
             (force-output (usocket:socket-stream connection)))
        (progn
          (format t "Closing connection~%")
          (usocket:socket-close connection))))))


(defun main-loop ()
  (loop while (server-struct-running-p *dz-server*)
        do (format t "Waiting for connection...~%")
              (let ((connection (accept-connection))
                (handle-connection connection)))))

(defun accept-connection ()
  (usocket:socket-accept (server-struct-listener-socket *dz-server*) :element-type 'character))

(defun handle-connection (connection)
  (format t "Connection made!~%")
   (unwind-protect
   (progn
     (format (usocket:socket-stream connection) "Hello there!")
     (force-output (usocket:socket-stream connection)))
   (progn
     (format t "Closing connection~%")
     (usocket:socket-close connection))))


;;; REFERENCE CODE etc.

(defun create-server (port)
  (let ((socket (usocket:socket-listen "127.0.0.1" port)))
    (format t "Server listening on port ~a~%" port)
    (unwind-protect
        (loop
          (format t "Waiting for connection...~%")
          (let ((connection (usocket:socket-accept socket 
                                                    :element-type 'character)))
            (format t "Connection accepted~%")
            (unwind-protect
                (progn
                  (format (usocket:socket-stream connection)
                          *http-not-found*)
                  (force-output (usocket:socket-stream connection)))
              (progn
                (format t "Closing connection~%")
                (usocket:socket-close connection)))))
      (progn
        (format t "Closing server socket~%")
        (usocket:socket-close socket)))))


;(defun dizzy-init (ip port)
;  (setf *DIZZY-SERVER* (make-dizzyserver :listener-socket (usocket:socket-listen ip port) :ip ip :port port :running-p t)))

;(defun dizzy-start-listening ()
 ; (usocket:socket-accept (dizzyserver-listener-socket *dizzy-server*) :element-type 'character))

;(defun dizzy-run-server (ip port)
;  (format t "Server is starting on ~a:~a~%" ip port) ;; TODO: add timestamp
;  (dizzy-init ip port)
;  (dizzy-start-listening))

;(format stream
;        "HTTP/1.1 200 OK~%~
;         Content-Type: text/html~%~
;         ~%~
;         <h1>Hello from Lisp</h1>")
;(force-output stream)



;(defun dizzy-shutdown-server ()
;  (format t "Server is closing...~%")
;  (when *dizzy-server*
;    (setf (dizzyserver-running-p *dizzy-server*) nil)
;    (usocket:socket-close (dizzyserver-listener-socket *dizzy-server*))
;    ;; Clear the global if you want:
;    (setf *dizzy-server* nil)))
 

;(defun dizzy-dump-server-info (output-stream)
; (if *DIZZY-SERVER*
;     (if (dizzyserver-running-p *DIZZY-SERVER*)
;         (format output-stream "Server is RUNNING on ~a:~a~%"
;                 (dizzyserver-ip *DIZZY-SERVER*)
;                 (dizzyserver-port *DIZZY-SERVER*))
;         (format output-stream "Server is OFFLINE!"))
;     (format output-stream "Server not INITIALIZED[NULL]!")))




;(defun dizzy-dump-server-info (output-stream)
;  ;; Only print info if the server exists
;  (when *dizzy-server*
;    ;; Check if the server is running
;    (if (dizzyserver-running-p *dizzy-server*)
;        (format output-stream "Server is RUNNING on ~a:~a~%"
;                (dizzyserver-ip *dizzy-server*)
;                (dizzyserver-port *dizzy-server*))
;        (format output-stream "Server is OFFLINE!~%")))
;
;  ;; If the server does not exist
;  (unless *dizzy-server*
;    (format output-stream "Server not INITIALIZED!~%")))

