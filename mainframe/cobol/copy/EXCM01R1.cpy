      * ==================================================================
      * COPYBOOK : EXCM01R1 - AMER MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM01R1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-FILLER          PIC X(29).
