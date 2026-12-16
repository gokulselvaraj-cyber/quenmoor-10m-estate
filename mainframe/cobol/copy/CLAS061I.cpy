      * ==================================================================
      * COPYBOOK : CLAS061I - APAC1STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS061I.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-STATUS-CODE           PIC X(3).
           05  CLAS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAS-APPROVED-FLAG         PIC X.
           05  CLAS-CARGO-CLASS           PIC X(4).
           05  CLAS-COUNTRY-CODE          PIC X(2).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-FILLER          PIC X(22).
