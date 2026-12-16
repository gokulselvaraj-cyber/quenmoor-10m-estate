      * ==================================================================
      * COPYBOOK : EXPR013L - EMEA REINSURANCE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPR013L.
           05  EXPR-REC-TYPE        PIC X(2).
           05  EXPR-EXPOSURE-NO           PIC X(12).
           05  EXPR-REINSURANCE-REF       PIC X(10).
           05  EXPR-SETTLEMENT-DATE       PIC 9(8).
           05  EXPR-SETTLEMENT-DATE-R REDEFINES EXPR-SETTLEMENT-DATE.
               10  EXPR-YYYY  PIC 9(4).
               10  EXPR-MM    PIC 99.
               10  EXPR-DD    PIC 99.
           05  EXPR-PRIORITY              PIC S9(9) COMP.
           05  EXPR-LIEN-FLAG             PIC X.
           05  EXPR-REMARKS               PIC X(120).
           05  EXPR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPR-TREATY-REF            PIC X(12).
           05  EXPR-BROKER-REF            PIC X(14).
           05  EXPR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPR-CREATED-TS            PIC X(26).
           05  EXPR-PORT-OF-LOADING       PIC X(5).
           05  EXPR-FILLER          PIC X(25).
