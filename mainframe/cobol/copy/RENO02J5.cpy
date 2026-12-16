      * ==================================================================
      * COPYBOOK : RENO02J5 - NORDIC OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO02J5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(12).
           05  RENO-CANCELLED-FLAG        PIC X.
           05  RENO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENO-LINE-COUNT            PIC S9(9) COMP.
           05  RENO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-CREATED-TS            PIC X(26).
           05  RENO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENO-CONTACT-EMAIL         PIC X(80).
           05  RENO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENO-FILLER          PIC X(33).
