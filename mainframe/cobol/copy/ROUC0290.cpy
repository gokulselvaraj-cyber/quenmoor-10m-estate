      * ==================================================================
      * COPYBOOK : ROUC0290 - NORDIC CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC0290.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(10).
           05  ROUC-LINE-COUNT            PIC S9(9) COMP.
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-STATUS-CODE           PIC X(3).
           05  ROUC-QUANTITY              PIC S9(9) COMP.
           05  ROUC-CARGO-CLASS           PIC X(4).
           05  ROUC-BROKER-REF            PIC X(14).
           05  ROUC-CONTACT-EMAIL         PIC X(80).
           05  ROUC-CANCELLED-FLAG        PIC X.
           05  ROUC-FILLER          PIC X(28).
