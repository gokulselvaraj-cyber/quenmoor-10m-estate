      * ==================================================================
      * COPYBOOK : HOLH02WB - IBERIA HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH02WB.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(12).
           05  HOLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLH-PORT-OF-LOADING       PIC X(5).
           05  HOLH-EFFECTIVE-DATE        PIC 9(8).
           05  HOLH-EFFECTIVE-DATE-R REDEFINES HOLH-EFFECTIVE-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-EXPIRY-DATE           PIC 9(8).
           05  HOLH-EXPIRY-DATE-R REDEFINES HOLH-EXPIRY-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLH-PERIL-CODE            PIC X(4).
           05  HOLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLH-CREATED-BY            PIC X(12).
           05  HOLH-SETTLEMENT-DATE       PIC 9(8).
           05  HOLH-SETTLEMENT-DATE-R REDEFINES HOLH-SETTLEMENT-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-VESSEL-NAME           PIC X(40).
           05  HOLH-PRIORITY              PIC S9(9) COMP.
           05  HOLH-FILLER          PIC X(27).
