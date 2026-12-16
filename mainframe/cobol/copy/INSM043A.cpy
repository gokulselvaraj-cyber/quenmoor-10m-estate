      * ==================================================================
      * COPYBOOK : INSM043A - BALTIC MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM043A.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-INSURED-NAME          PIC X(60).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(38).
