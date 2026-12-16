      * ==================================================================
      * COPYBOOK : SLIM01KH - APAC MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM01KH.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(10).
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-SURVEYOR-REF          PIC X(12).
           05  SLIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIM-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIM-CURRENCY-CODE         PIC X(3).
           05  SLIM-EFFECTIVE-DATE        PIC 9(8).
           05  SLIM-EFFECTIVE-DATE-R REDEFINES SLIM-EFFECTIVE-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-REMARKS               PIC X(120).
           05  SLIM-TREATY-REF            PIC X(12).
           05  SLIM-STATUS-CODE           PIC X(3).
           05  SLIM-FILLER          PIC X(33).
