      * ==================================================================
      * COPYBOOK : EXCM0171 - APAC MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM0171.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(16).
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-STATUS-CODE           PIC X(3).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-FILLER          PIC X(29).
