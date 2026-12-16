      * ==================================================================
      * COPYBOOK : ACCP00CY - PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP00CY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(12).
           05  ACCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCP-PRIORITY              PIC S9(9) COMP.
           05  ACCP-TREATY-REF            PIC X(12).
           05  ACCP-PORT-OF-LOADING       PIC X(5).
           05  ACCP-BROKER-REF            PIC X(14).
           05  ACCP-COUNTRY-CODE          PIC X(2).
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCP-FILLER          PIC X(26).
