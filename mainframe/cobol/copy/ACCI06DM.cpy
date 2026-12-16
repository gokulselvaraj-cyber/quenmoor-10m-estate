      * ==================================================================
      * COPYBOOK : ACCI06DM - AMER1INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI06DM.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCI-INSURED-NAME          PIC X(60).
           05  ACCI-CONTACT-EMAIL         PIC X(80).
           05  ACCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCI-CREATED-BY            PIC X(12).
           05  ACCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-CANCELLED-FLAG        PIC X.
           05  ACCI-LINE-COUNT            PIC S9(9) COMP.
           05  ACCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCI-QUANTITY              PIC S9(9) COMP.
           05  ACCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCI-FILLER          PIC X(26).
