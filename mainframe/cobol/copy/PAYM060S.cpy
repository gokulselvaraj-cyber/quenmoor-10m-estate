      * ==================================================================
      * COPYBOOK : PAYM060S - APAC1MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM060S.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(10).
           05  PAYM-LINE-COUNT            PIC S9(9) COMP.
           05  PAYM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYM-REMARKS               PIC X(120).
           05  PAYM-PRIORITY              PIC S9(9) COMP.
           05  PAYM-QUANTITY              PIC S9(9) COMP.
           05  PAYM-VOYAGE-REF            PIC X(16).
           05  PAYM-APPROVED-FLAG         PIC X.
           05  PAYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYM-EFFECTIVE-DATE        PIC 9(8).
           05  PAYM-EFFECTIVE-DATE-R REDEFINES PAYM-EFFECTIVE-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-FILLER          PIC X(20).
