      * ==================================================================
      * COPYBOOK : SURS02SG - IBERIA STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS02SG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(16).
           05  SURS-CURRENCY-CODE         PIC X(3).
           05  SURS-SURVEYOR-REF          PIC X(12).
           05  SURS-QUANTITY              PIC S9(9) COMP.
           05  SURS-APPROVED-FLAG         PIC X.
           05  SURS-CREATED-TS            PIC X(26).
           05  SURS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURS-INSURED-NAME          PIC X(60).
           05  SURS-BROKER-REF            PIC X(14).
           05  SURS-CARGO-CLASS           PIC X(4).
           05  SURS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURS-FILLER          PIC X(32).
