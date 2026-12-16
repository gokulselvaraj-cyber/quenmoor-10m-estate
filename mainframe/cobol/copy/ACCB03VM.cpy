      * ==================================================================
      * COPYBOOK : ACCB03VM - GULF BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB03VM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(10).
           05  ACCB-CURRENCY-CODE         PIC X(3).
           05  ACCB-CREATED-TS            PIC X(26).
           05  ACCB-LINE-COUNT            PIC S9(9) COMP.
           05  ACCB-TREATY-REF            PIC X(12).
           05  ACCB-COUNTRY-CODE          PIC X(2).
           05  ACCB-CREATED-BY            PIC X(12).
           05  ACCB-PRIORITY              PIC S9(9) COMP.
           05  ACCB-SETTLEMENT-DATE       PIC 9(8).
           05  ACCB-SETTLEMENT-DATE-R REDEFINES ACCB-SETTLEMENT-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-FILLER          PIC X(26).
