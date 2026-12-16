      * ==================================================================
      * COPYBOOK : POLR04TC - LEVANT REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR04TC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-PRIORITY              PIC S9(9) COMP.
           05  POLR-CURRENCY-CODE         PIC X(3).
           05  POLR-CANCELLED-FLAG        PIC X.
           05  POLR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLR-PERIL-CODE            PIC X(4).
           05  POLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLR-CREATED-TS            PIC X(26).
           05  POLR-REMARKS               PIC X(120).
           05  POLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLR-LINE-COUNT            PIC S9(9) COMP.
           05  POLR-PORT-OF-LOADING       PIC X(5).
           05  POLR-EXPIRY-DATE           PIC 9(8).
           05  POLR-EXPIRY-DATE-R REDEFINES POLR-EXPIRY-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-FILLER          PIC X(16).
