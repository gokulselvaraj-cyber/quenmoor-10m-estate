      * ==================================================================
      * COPYBOOK : SETM03BF - IBERIA MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM03BF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(10).
           05  SETM-QUANTITY              PIC S9(9) COMP.
           05  SETM-INSURED-NAME          PIC X(60).
           05  SETM-EXPIRY-DATE           PIC 9(8).
           05  SETM-EXPIRY-DATE-R REDEFINES SETM-EXPIRY-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-PORT-OF-DISCHARGE     PIC X(5).
           05  SETM-STATUS-CODE           PIC X(3).
           05  SETM-EFFECTIVE-DATE        PIC 9(8).
           05  SETM-EFFECTIVE-DATE-R REDEFINES SETM-EFFECTIVE-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-UPDATED-TS            PIC X(26).
           05  SETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETM-CARGO-CLASS           PIC X(4).
           05  SETM-CONTACT-EMAIL         PIC X(80).
           05  SETM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETM-FILLER          PIC X(19).
