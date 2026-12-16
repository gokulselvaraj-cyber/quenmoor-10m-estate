      * ==================================================================
      * COPYBOOK : CONT06JY - AMER1TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT06JY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(16).
           05  CONT-SETTLEMENT-DATE       PIC 9(8).
           05  CONT-SETTLEMENT-DATE-R REDEFINES CONT-SETTLEMENT-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-INSURED-NAME          PIC X(60).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONT-TREATY-REF            PIC X(12).
           05  CONT-APPROVED-FLAG         PIC X.
           05  CONT-CANCELLED-FLAG        PIC X.
           05  CONT-PORT-OF-DISCHARGE     PIC X(5).
           05  CONT-EXPIRY-DATE           PIC 9(8).
           05  CONT-EXPIRY-DATE-R REDEFINES CONT-EXPIRY-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONT-FILLER          PIC X(38).
