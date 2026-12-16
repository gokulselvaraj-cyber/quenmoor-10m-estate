      * ==================================================================
      * COPYBOOK : REFR02UV - IBERIA REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR02UV.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(10).
           05  REFR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFR-VESSEL-NAME           PIC X(40).
           05  REFR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFR-CREATED-TS            PIC X(26).
           05  REFR-TREATY-REF            PIC X(12).
           05  REFR-CARGO-CLASS           PIC X(4).
           05  REFR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFR-LINE-COUNT            PIC S9(9) COMP.
           05  REFR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFR-FILLER          PIC X(23).
