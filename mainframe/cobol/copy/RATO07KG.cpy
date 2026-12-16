      * ==================================================================
      * COPYBOOK : RATO07KG - IBERIA1OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO07KG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(16).
           05  RATO-TREATY-REF            PIC X(12).
           05  RATO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATO-CREATED-TS            PIC X(26).
           05  RATO-REMARKS               PIC X(120).
           05  RATO-UPDATED-TS            PIC X(26).
           05  RATO-LINE-COUNT            PIC S9(9) COMP.
           05  RATO-VESSEL-NAME           PIC X(40).
           05  RATO-EXPIRY-DATE           PIC 9(8).
           05  RATO-EXPIRY-DATE-R REDEFINES RATO-EXPIRY-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATO-FILLER          PIC X(32).
