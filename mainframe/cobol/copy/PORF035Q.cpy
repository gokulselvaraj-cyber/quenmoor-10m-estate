      * ==================================================================
      * COPYBOOK : PORF035Q - IBERIA FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF035Q.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(10).
           05  PORF-CREATED-TS            PIC X(26).
           05  PORF-PORT-OF-LOADING       PIC X(5).
           05  PORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORF-APPROVED-FLAG         PIC X.
           05  PORF-BROKER-REF            PIC X(14).
           05  PORF-EXPIRY-DATE           PIC 9(8).
           05  PORF-EXPIRY-DATE-R REDEFINES PORF-EXPIRY-DATE.
               10  PORF-YYYY  PIC 9(4).
               10  PORF-MM    PIC 99.
               10  PORF-DD    PIC 99.
           05  PORF-CURRENCY-CODE         PIC X(3).
           05  PORF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORF-EFFECTIVE-DATE        PIC 9(8).
           05  PORF-EFFECTIVE-DATE-R REDEFINES PORF-EFFECTIVE-DATE.
               10  PORF-YYYY  PIC 9(4).
               10  PORF-MM    PIC 99.
               10  PORF-DD    PIC 99.
           05  PORF-FILLER          PIC X(30).
