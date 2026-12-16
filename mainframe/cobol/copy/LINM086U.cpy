      * ==================================================================
      * COPYBOOK : LINM086U - GULF1MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM086U.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(10).
           05  LINM-TREATY-REF            PIC X(12).
           05  LINM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINM-PORT-OF-DISCHARGE     PIC X(5).
           05  LINM-LINE-COUNT            PIC S9(9) COMP.
           05  LINM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINM-CREATED-TS            PIC X(26).
           05  LINM-SURVEYOR-REF          PIC X(12).
           05  LINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-PERIL-CODE            PIC X(4).
           05  LINM-APPROVED-FLAG         PIC X.
           05  LINM-PORT-OF-LOADING       PIC X(5).
           05  LINM-FILLER          PIC X(22).
