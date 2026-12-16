      * ==================================================================
      * COPYBOOK : DEPB03CX - GULF BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB03CX.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(16).
           05  DEPB-PORT-OF-LOADING       PIC X(5).
           05  DEPB-INSURED-NAME          PIC X(60).
           05  DEPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPB-CANCELLED-FLAG        PIC X.
           05  DEPB-COUNTRY-CODE          PIC X(2).
           05  DEPB-CURRENCY-CODE         PIC X(3).
           05  DEPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPB-EXPIRY-DATE           PIC 9(8).
           05  DEPB-EXPIRY-DATE-R REDEFINES DEPB-EXPIRY-DATE.
               10  DEPB-YYYY  PIC 9(4).
               10  DEPB-MM    PIC 99.
               10  DEPB-DD    PIC 99.
           05  DEPB-FILLER          PIC X(25).
