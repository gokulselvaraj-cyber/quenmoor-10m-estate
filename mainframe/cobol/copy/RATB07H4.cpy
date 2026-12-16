      * ==================================================================
      * COPYBOOK : RATB07H4 - IBERIA1BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB07H4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(10).
           05  RATB-CREATED-TS            PIC X(26).
           05  RATB-CANCELLED-FLAG        PIC X.
           05  RATB-PORT-OF-LOADING       PIC X(5).
           05  RATB-LIEN-FLAG             PIC X.
           05  RATB-TREATY-REF            PIC X(12).
           05  RATB-REMARKS               PIC X(120).
           05  RATB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATB-SURVEYOR-REF          PIC X(12).
           05  RATB-SETTLEMENT-DATE       PIC 9(8).
           05  RATB-SETTLEMENT-DATE-R REDEFINES RATB-SETTLEMENT-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-FILLER          PIC X(32).
