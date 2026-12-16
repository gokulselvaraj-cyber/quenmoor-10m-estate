      * ==================================================================
      * COPYBOOK : REFB07WJ - GULF1BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB07WJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(12).
           05  REFB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFB-INSURED-NAME          PIC X(60).
           05  REFB-LINE-COUNT            PIC S9(9) COMP.
           05  REFB-LIEN-FLAG             PIC X.
           05  REFB-CARGO-CLASS           PIC X(4).
           05  REFB-PRIORITY              PIC S9(9) COMP.
           05  REFB-REMARKS               PIC X(120).
           05  REFB-FILLER          PIC X(35).
