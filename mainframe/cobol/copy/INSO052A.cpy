      * ==================================================================
      * COPYBOOK : INSO052A - EMEA1OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO052A.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-LINE-COUNT            PIC S9(9) COMP.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-FILLER          PIC X(26).
