      * ==================================================================
      * COPYBOOK : PREO07IH - IBERIA1OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO07IH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(10).
           05  PREO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREO-QUANTITY              PIC S9(9) COMP.
           05  PREO-CURRENCY-CODE         PIC X(3).
           05  PREO-TREATY-REF            PIC X(12).
           05  PREO-VESSEL-NAME           PIC X(40).
           05  PREO-UPDATED-TS            PIC X(26).
           05  PREO-EXPIRY-DATE           PIC 9(8).
           05  PREO-EXPIRY-DATE-R REDEFINES PREO-EXPIRY-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-FILLER          PIC X(33).
