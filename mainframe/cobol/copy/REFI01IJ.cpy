      * ==================================================================
      * COPYBOOK : REFI01IJ - APAC INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI01IJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(12).
           05  REFI-APPROVED-FLAG         PIC X.
           05  REFI-CREATED-TS            PIC X(26).
           05  REFI-PORT-OF-DISCHARGE     PIC X(5).
           05  REFI-VOYAGE-REF            PIC X(16).
           05  REFI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-CARGO-CLASS           PIC X(4).
           05  REFI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-INSURED-NAME          PIC X(60).
           05  REFI-TREATY-REF            PIC X(12).
           05  REFI-CREATED-BY            PIC X(12).
           05  REFI-FILLER          PIC X(35).
