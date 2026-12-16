      * ==================================================================
      * COPYBOOK : EXPI01Z9 - AMER INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI01Z9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(12).
           05  EXPI-CREATED-TS            PIC X(26).
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-STATUS-CODE           PIC X(3).
           05  EXPI-QUANTITY              PIC S9(9) COMP.
           05  EXPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPI-SETTLEMENT-DATE       PIC 9(8).
           05  EXPI-SETTLEMENT-DATE-R REDEFINES EXPI-SETTLEMENT-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPI-CURRENCY-CODE         PIC X(3).
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-FILLER          PIC X(37).
