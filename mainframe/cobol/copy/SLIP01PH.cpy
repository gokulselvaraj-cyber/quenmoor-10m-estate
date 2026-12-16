      * ==================================================================
      * COPYBOOK : SLIP01PH - AMER PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP01PH.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(12).
           05  SLIP-CREATED-BY            PIC X(12).
           05  SLIP-COUNTRY-CODE          PIC X(2).
           05  SLIP-PRIORITY              PIC S9(9) COMP.
           05  SLIP-APPROVED-FLAG         PIC X.
           05  SLIP-EXPIRY-DATE           PIC 9(8).
           05  SLIP-EXPIRY-DATE-R REDEFINES SLIP-EXPIRY-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-TREATY-REF            PIC X(12).
           05  SLIP-PERIL-CODE            PIC X(4).
           05  SLIP-SETTLEMENT-DATE       PIC 9(8).
           05  SLIP-SETTLEMENT-DATE-R REDEFINES SLIP-SETTLEMENT-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-LINE-COUNT            PIC S9(9) COMP.
           05  SLIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIP-PORT-OF-LOADING       PIC X(5).
           05  SLIP-UPDATED-TS            PIC X(26).
           05  SLIP-FILLER          PIC X(21).
