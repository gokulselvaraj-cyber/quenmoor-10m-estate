      * ==================================================================
      * COPYBOOK : CANO05TI - APAC1OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO05TI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(12).
           05  CANO-CREATED-BY            PIC X(12).
           05  CANO-STATUS-CODE           PIC X(3).
           05  CANO-PORT-OF-DISCHARGE     PIC X(5).
           05  CANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANO-APPROVED-FLAG         PIC X.
           05  CANO-QUANTITY              PIC S9(9) COMP.
           05  CANO-TREATY-REF            PIC X(12).
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-SETTLEMENT-DATE       PIC 9(8).
           05  CANO-SETTLEMENT-DATE-R REDEFINES CANO-SETTLEMENT-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-PERIL-CODE            PIC X(4).
           05  CANO-FILLER          PIC X(22).
