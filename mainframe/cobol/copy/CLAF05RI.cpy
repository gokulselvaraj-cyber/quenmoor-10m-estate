      * ==================================================================
      * COPYBOOK : CLAF05RI - APAC1FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF05RI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(12).
           05  CLAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAF-EXPIRY-DATE           PIC 9(8).
           05  CLAF-EXPIRY-DATE-R REDEFINES CLAF-EXPIRY-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-PERIL-CODE            PIC X(4).
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-CONTACT-EMAIL         PIC X(80).
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-FILLER          PIC X(22).
