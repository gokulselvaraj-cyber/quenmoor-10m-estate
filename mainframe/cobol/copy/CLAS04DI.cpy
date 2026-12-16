      * ==================================================================
      * COPYBOOK : CLAS04DI - BALTIC STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS04DI.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAS-LIEN-FLAG             PIC X.
           05  CLAS-PRIORITY              PIC S9(9) COMP.
           05  CLAS-CARGO-CLASS           PIC X(4).
           05  CLAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-FILLER          PIC X(22).
