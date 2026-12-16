      * ==================================================================
      * COPYBOOK : PAYL02BG - NORDIC LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL02BG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(10).
           05  PAYL-LINE-COUNT            PIC S9(9) COMP.
           05  PAYL-CREATED-BY            PIC X(12).
           05  PAYL-APPROVED-FLAG         PIC X.
           05  PAYL-SURVEYOR-REF          PIC X(12).
           05  PAYL-PORT-OF-LOADING       PIC X(5).
           05  PAYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYL-CURRENCY-CODE         PIC X(3).
           05  PAYL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-SETTLEMENT-DATE       PIC 9(8).
           05  PAYL-SETTLEMENT-DATE-R REDEFINES PAYL-SETTLEMENT-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-EFFECTIVE-DATE        PIC 9(8).
           05  PAYL-EFFECTIVE-DATE-R REDEFINES PAYL-EFFECTIVE-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-FILLER          PIC X(20).
