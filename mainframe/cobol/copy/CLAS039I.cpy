      * ==================================================================
      * COPYBOOK : CLAS039I - IBERIA STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS039I.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-VOYAGE-REF            PIC X(16).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-CARGO-CLASS           PIC X(4).
           05  CLAS-STATUS-CODE           PIC X(3).
           05  CLAS-COUNTRY-CODE          PIC X(2).
           05  CLAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAS-PERIL-CODE            PIC X(4).
           05  CLAS-PRIORITY              PIC S9(9) COMP.
           05  CLAS-FILLER          PIC X(22).
