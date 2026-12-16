      * ==================================================================
      * COPYBOOK : REFP06LV - AMER1PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP06LV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFP-CANCELLED-FLAG        PIC X.
           05  REFP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFP-VOYAGE-REF            PIC X(16).
           05  REFP-SURVEYOR-REF          PIC X(12).
           05  REFP-APPROVED-FLAG         PIC X.
           05  REFP-LIEN-FLAG             PIC X.
           05  REFP-PRIORITY              PIC S9(9) COMP.
           05  REFP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFP-CARGO-CLASS           PIC X(4).
           05  REFP-FILLER          PIC X(35).
