      * ==================================================================
      * COPYBOOK : LINC033I - IBERIA CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC033I.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(16).
           05  LINC-CREATED-BY            PIC X(12).
           05  LINC-PORT-OF-LOADING       PIC X(5).
           05  LINC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINC-APPROVED-FLAG         PIC X.
           05  LINC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-PERIL-CODE            PIC X(4).
           05  LINC-FILLER          PIC X(22).
