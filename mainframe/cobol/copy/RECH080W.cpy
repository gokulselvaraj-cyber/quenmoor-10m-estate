      * ==================================================================
      * COPYBOOK : RECH080W - GULF1HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH080W.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-VOYAGE-REF            PIC X(16).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-VESSEL-NAME           PIC X(40).
           05  RECH-CONTACT-EMAIL         PIC X(80).
           05  RECH-SETTLEMENT-DATE       PIC 9(8).
           05  RECH-SETTLEMENT-DATE-R REDEFINES RECH-SETTLEMENT-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-FILLER          PIC X(24).
