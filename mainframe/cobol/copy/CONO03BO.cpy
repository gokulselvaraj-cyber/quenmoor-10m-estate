      * ==================================================================
      * COPYBOOK : CONO03BO - IBERIA OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO03BO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-BROKER-REF            PIC X(14).
           05  CONO-TREATY-REF            PIC X(12).
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-UPDATED-TS            PIC X(26).
           05  CONO-CURRENCY-CODE         PIC X(3).
           05  CONO-SURVEYOR-REF          PIC X(12).
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-FILLER          PIC X(28).
