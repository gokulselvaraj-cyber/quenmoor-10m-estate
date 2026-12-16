      * ==================================================================
      * COPYBOOK : SLII08A5 - GULF1INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII08A5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(16).
           05  SLII-EXPIRY-DATE           PIC 9(8).
           05  SLII-EXPIRY-DATE-R REDEFINES SLII-EXPIRY-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLII-CREATED-TS            PIC X(26).
           05  SLII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-BROKER-REF            PIC X(14).
           05  SLII-STATUS-CODE           PIC X(3).
           05  SLII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLII-VESSEL-NAME           PIC X(40).
           05  SLII-SETTLEMENT-DATE       PIC 9(8).
           05  SLII-SETTLEMENT-DATE-R REDEFINES SLII-SETTLEMENT-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-UPDATED-TS            PIC X(26).
           05  SLII-FILLER          PIC X(21).
