      * ==================================================================
      * COPYBOOK : CLAS05HI - EMEA1STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS05HI.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-EXPIRY-DATE           PIC 9(8).
           05  CLAS-EXPIRY-DATE-R REDEFINES CLAS-EXPIRY-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-CARGO-CLASS           PIC X(4).
           05  CLAS-TREATY-REF            PIC X(12).
           05  CLAS-CONTACT-EMAIL         PIC X(80).
           05  CLAS-VOYAGE-REF            PIC X(16).
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-INSURED-NAME          PIC X(60).
           05  CLAS-FILLER          PIC X(22).
