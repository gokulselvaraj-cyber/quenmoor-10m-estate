      * ==================================================================
      * COPYBOOK : CLAF06VI - NORDIC1FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF06VI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-EFFECTIVE-DATE        PIC 9(8).
           05  CLAF-EFFECTIVE-DATE-R REDEFINES CLAF-EFFECTIVE-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAF-CANCELLED-FLAG        PIC X.
           05  CLAF-TREATY-REF            PIC X(12).
           05  CLAF-CREATED-BY            PIC X(12).
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAF-EXPIRY-DATE           PIC 9(8).
           05  CLAF-EXPIRY-DATE-R REDEFINES CLAF-EXPIRY-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-FILLER          PIC X(22).
