      * ==================================================================
      * COPYBOOK : HOLP02IZ - NORDIC PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP02IZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(10).
           05  HOLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-PRIORITY              PIC S9(9) COMP.
           05  HOLP-EXPIRY-DATE           PIC 9(8).
           05  HOLP-EXPIRY-DATE-R REDEFINES HOLP-EXPIRY-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-CREATED-TS            PIC X(26).
           05  HOLP-CANCELLED-FLAG        PIC X.
           05  HOLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLP-CREATED-BY            PIC X(12).
           05  HOLP-FILLER          PIC X(27).
