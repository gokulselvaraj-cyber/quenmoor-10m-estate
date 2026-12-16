      * ==================================================================
      * COPYBOOK : CANL0156 - APAC LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL0156.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(16).
           05  CANL-SURVEYOR-REF          PIC X(12).
           05  CANL-CANCELLED-FLAG        PIC X.
           05  CANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-CREATED-BY            PIC X(12).
           05  CANL-EFFECTIVE-DATE        PIC 9(8).
           05  CANL-EFFECTIVE-DATE-R REDEFINES CANL-EFFECTIVE-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANL-FILLER          PIC X(34).
