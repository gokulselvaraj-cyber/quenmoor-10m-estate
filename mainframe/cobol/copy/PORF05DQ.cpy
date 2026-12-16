      * ==================================================================
      * COPYBOOK : PORF05DQ - EMEA1FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF05DQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(10).
           05  PORF-CURRENCY-CODE         PIC X(3).
           05  PORF-VESSEL-NAME           PIC X(40).
           05  PORF-BROKER-REF            PIC X(14).
           05  PORF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORF-CONTACT-EMAIL         PIC X(80).
           05  PORF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORF-PORT-OF-DISCHARGE     PIC X(5).
           05  PORF-EXPIRY-DATE           PIC 9(8).
           05  PORF-EXPIRY-DATE-R REDEFINES PORF-EXPIRY-DATE.
               10  PORF-YYYY  PIC 9(4).
               10  PORF-MM    PIC 99.
               10  PORF-DD    PIC 99.
           05  PORF-PRIORITY              PIC S9(9) COMP.
           05  PORF-PORT-OF-LOADING       PIC X(5).
           05  PORF-QUANTITY              PIC S9(9) COMP.
           05  PORF-FILLER          PIC X(30).
