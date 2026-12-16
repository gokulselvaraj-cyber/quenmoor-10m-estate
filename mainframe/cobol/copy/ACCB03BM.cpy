      * ==================================================================
      * COPYBOOK : ACCB03BM - IBERIA BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB03BM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(12).
           05  ACCB-TREATY-REF            PIC X(12).
           05  ACCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCB-CURRENCY-CODE         PIC X(3).
           05  ACCB-EFFECTIVE-DATE        PIC 9(8).
           05  ACCB-EFFECTIVE-DATE-R REDEFINES ACCB-EFFECTIVE-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCB-SURVEYOR-REF          PIC X(12).
           05  ACCB-STATUS-CODE           PIC X(3).
           05  ACCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCB-FILLER          PIC X(26).
