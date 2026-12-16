      * ==================================================================
      * COPYBOOK : SETO01IF - APAC OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO01IF.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(10).
           05  SETO-SURVEYOR-REF          PIC X(12).
           05  SETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-PORT-OF-LOADING       PIC X(5).
           05  SETO-VOYAGE-REF            PIC X(16).
           05  SETO-APPROVED-FLAG         PIC X.
           05  SETO-TREATY-REF            PIC X(12).
           05  SETO-VESSEL-NAME           PIC X(40).
           05  SETO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETO-FILLER          PIC X(31).
