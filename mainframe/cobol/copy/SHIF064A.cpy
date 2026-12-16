      * ==================================================================
      * COPYBOOK : SHIF064A - AMER1FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF064A.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(10).
           05  SHIF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIF-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIF-PERIL-CODE            PIC X(4).
           05  SHIF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIF-SETTLEMENT-DATE       PIC 9(8).
           05  SHIF-SETTLEMENT-DATE-R REDEFINES SHIF-SETTLEMENT-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-APPROVED-FLAG         PIC X.
           05  SHIF-CANCELLED-FLAG        PIC X.
           05  SHIF-CREATED-BY            PIC X(12).
           05  SHIF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIF-FILLER          PIC X(26).
