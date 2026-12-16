      * ==================================================================
      * COPYBOOK : CERI03JB - GULF INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI03JB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(16).
           05  CERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERI-PORT-OF-DISCHARGE     PIC X(5).
           05  CERI-QUANTITY              PIC S9(9) COMP.
           05  CERI-BROKER-REF            PIC X(14).
           05  CERI-INSURED-NAME          PIC X(60).
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-CONTACT-EMAIL         PIC X(80).
           05  CERI-UPDATED-TS            PIC X(26).
           05  CERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERI-CURRENCY-CODE         PIC X(3).
           05  CERI-SETTLEMENT-DATE       PIC 9(8).
           05  CERI-SETTLEMENT-DATE-R REDEFINES CERI-SETTLEMENT-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-EXPIRY-DATE           PIC 9(8).
           05  CERI-EXPIRY-DATE-R REDEFINES CERI-EXPIRY-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-FILLER          PIC X(39).
