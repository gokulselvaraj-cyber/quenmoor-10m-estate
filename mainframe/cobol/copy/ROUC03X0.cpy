      * ==================================================================
      * COPYBOOK : ROUC03X0 - BALTIC CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC03X0.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(10).
           05  ROUC-STATUS-CODE           PIC X(3).
           05  ROUC-UPDATED-TS            PIC X(26).
           05  ROUC-QUANTITY              PIC S9(9) COMP.
           05  ROUC-CREATED-TS            PIC X(26).
           05  ROUC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-INSURED-NAME          PIC X(60).
           05  ROUC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUC-LIEN-FLAG             PIC X.
           05  ROUC-PORT-OF-LOADING       PIC X(5).
           05  ROUC-PERIL-CODE            PIC X(4).
           05  ROUC-FILLER          PIC X(28).
