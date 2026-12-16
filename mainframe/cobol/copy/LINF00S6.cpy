      * ==================================================================
      * COPYBOOK : LINF00S6 - EMEA FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF00S6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(16).
           05  LINF-SETTLEMENT-DATE       PIC 9(8).
           05  LINF-SETTLEMENT-DATE-R REDEFINES LINF-SETTLEMENT-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-QUANTITY              PIC S9(9) COMP.
           05  LINF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINF-CURRENCY-CODE         PIC X(3).
           05  LINF-UPDATED-TS            PIC X(26).
           05  LINF-CREATED-BY            PIC X(12).
           05  LINF-VOYAGE-REF            PIC X(16).
           05  LINF-FILLER          PIC X(22).
