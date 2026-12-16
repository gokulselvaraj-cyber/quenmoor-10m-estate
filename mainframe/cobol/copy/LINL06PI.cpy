      * ==================================================================
      * COPYBOOK : LINL06PI - NORDIC1LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL06PI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(16).
           05  LINL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINL-LIEN-FLAG             PIC X.
           05  LINL-CREATED-BY            PIC X(12).
           05  LINL-SETTLEMENT-DATE       PIC 9(8).
           05  LINL-SETTLEMENT-DATE-R REDEFINES LINL-SETTLEMENT-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINL-STATUS-CODE           PIC X(3).
           05  LINL-FILLER          PIC X(22).
