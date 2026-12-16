      * ==================================================================
      * COPYBOOK : CANS039U - IBERIA STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS039U.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(16).
           05  CANS-LINE-COUNT            PIC S9(9) COMP.
           05  CANS-BROKER-REF            PIC X(14).
           05  CANS-CREATED-TS            PIC X(26).
           05  CANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANS-PERIL-CODE            PIC X(4).
           05  CANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANS-FILLER          PIC X(34).
