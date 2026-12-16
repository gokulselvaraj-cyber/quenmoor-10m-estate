      * ==================================================================
      * COPYBOOK : COMT02U6 - IBERIA TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT02U6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(10).
           05  COMT-PRIORITY              PIC S9(9) COMP.
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-TREATY-REF            PIC X(12).
           05  COMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMT-CURRENCY-CODE         PIC X(3).
           05  COMT-CREATED-BY            PIC X(12).
           05  COMT-SETTLEMENT-DATE       PIC 9(8).
           05  COMT-SETTLEMENT-DATE-R REDEFINES COMT-SETTLEMENT-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-BROKER-REF            PIC X(14).
           05  COMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMT-APPROVED-FLAG         PIC X.
           05  COMT-FILLER          PIC X(22).
