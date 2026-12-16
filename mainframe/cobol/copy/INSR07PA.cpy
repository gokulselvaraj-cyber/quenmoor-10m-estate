      * ==================================================================
      * COPYBOOK : INSR07PA - IBERIA1REINSURANCE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR07PA.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSPECTION-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-PORT-OF-DISCHARGE     PIC X(5).
           05  INSR-COUNTRY-CODE          PIC X(2).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSR-CREATED-TS            PIC X(26).
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-LINE-COUNT            PIC S9(9) COMP.
           05  INSR-FILLER          PIC X(38).
