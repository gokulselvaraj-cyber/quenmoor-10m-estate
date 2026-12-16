      * ==================================================================
      * COPYBOOK : PORH04YQ - LEVANT HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH04YQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(10).
           05  PORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORH-BROKER-REF            PIC X(14).
           05  PORH-PERIL-CODE            PIC X(4).
           05  PORH-UPDATED-TS            PIC X(26).
           05  PORH-EFFECTIVE-DATE        PIC 9(8).
           05  PORH-EFFECTIVE-DATE-R REDEFINES PORH-EFFECTIVE-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORH-SETTLEMENT-DATE       PIC 9(8).
           05  PORH-SETTLEMENT-DATE-R REDEFINES PORH-SETTLEMENT-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORH-EXPIRY-DATE           PIC 9(8).
           05  PORH-EXPIRY-DATE-R REDEFINES PORH-EXPIRY-DATE.
               10  PORH-YYYY  PIC 9(4).
               10  PORH-MM    PIC 99.
               10  PORH-DD    PIC 99.
           05  PORH-VOYAGE-REF            PIC X(16).
           05  PORH-QUANTITY              PIC S9(9) COMP.
           05  PORH-LINE-COUNT            PIC S9(9) COMP.
           05  PORH-FILLER          PIC X(18).
