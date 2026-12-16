      * ==================================================================
      * COPYBOOK : CURB06YR - NORDIC1BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB06YR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(10).
           05  CURB-LIEN-FLAG             PIC X.
           05  CURB-CARGO-CLASS           PIC X(4).
           05  CURB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURB-LINE-COUNT            PIC S9(9) COMP.
           05  CURB-APPROVED-FLAG         PIC X.
           05  CURB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURB-FILLER          PIC X(19).
