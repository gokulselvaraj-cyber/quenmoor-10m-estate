      * ==================================================================
      * COPYBOOK : LINL029I - NORDIC LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL029I.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-PRIORITY              PIC S9(9) COMP.
           05  LINL-CURRENCY-CODE         PIC X(3).
           05  LINL-STATUS-CODE           PIC X(3).
           05  LINL-TREATY-REF            PIC X(12).
           05  LINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-CREATED-TS            PIC X(26).
           05  LINL-SETTLEMENT-DATE       PIC 9(8).
           05  LINL-SETTLEMENT-DATE-R REDEFINES LINL-SETTLEMENT-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-APPROVED-FLAG         PIC X.
           05  LINL-PORT-OF-DISCHARGE     PIC X(5).
           05  LINL-FILLER          PIC X(22).
