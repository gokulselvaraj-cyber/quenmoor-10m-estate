      * ==================================================================
      * COPYBOOK : SLIP02TH - IBERIA PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP02TH.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(10).
           05  SLIP-PORT-OF-LOADING       PIC X(5).
           05  SLIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIP-SETTLEMENT-DATE       PIC 9(8).
           05  SLIP-SETTLEMENT-DATE-R REDEFINES SLIP-SETTLEMENT-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-COUNTRY-CODE          PIC X(2).
           05  SLIP-APPROVED-FLAG         PIC X.
           05  SLIP-BROKER-REF            PIC X(14).
           05  SLIP-CREATED-BY            PIC X(12).
           05  SLIP-EFFECTIVE-DATE        PIC 9(8).
           05  SLIP-EFFECTIVE-DATE-R REDEFINES SLIP-EFFECTIVE-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-FILLER          PIC X(21).
