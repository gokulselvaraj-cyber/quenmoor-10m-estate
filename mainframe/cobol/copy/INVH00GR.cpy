      * ==================================================================
      * COPYBOOK : INVH00GR - HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH00GR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(10).
           05  INVH-APPROVED-FLAG         PIC X.
           05  INVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-PORT-OF-DISCHARGE     PIC X(5).
           05  INVH-EXPIRY-DATE           PIC 9(8).
           05  INVH-EXPIRY-DATE-R REDEFINES INVH-EXPIRY-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVH-CURRENCY-CODE         PIC X(3).
           05  INVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-UPDATED-TS            PIC X(26).
           05  INVH-FILLER          PIC X(19).
