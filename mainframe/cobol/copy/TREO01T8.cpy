      * ==================================================================
      * COPYBOOK : TREO01T8 - AMER OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO01T8.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(10).
           05  TREO-CREATED-TS            PIC X(26).
           05  TREO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREO-EXPIRY-DATE           PIC 9(8).
           05  TREO-EXPIRY-DATE-R REDEFINES TREO-EXPIRY-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-QUANTITY              PIC S9(9) COMP.
           05  TREO-EFFECTIVE-DATE        PIC 9(8).
           05  TREO-EFFECTIVE-DATE-R REDEFINES TREO-EFFECTIVE-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREO-PORT-OF-LOADING       PIC X(5).
           05  TREO-INSURED-NAME          PIC X(60).
           05  TREO-BROKER-REF            PIC X(14).
           05  TREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREO-FILLER          PIC X(36).
