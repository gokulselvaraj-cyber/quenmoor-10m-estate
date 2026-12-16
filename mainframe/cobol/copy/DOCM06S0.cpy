      * ==================================================================
      * COPYBOOK : DOCM06S0 - NORDIC1MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM06S0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(16).
           05  DOCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-PRIORITY              PIC S9(9) COMP.
           05  DOCM-BROKER-REF            PIC X(14).
           05  DOCM-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCM-PORT-OF-LOADING       PIC X(5).
           05  DOCM-TREATY-REF            PIC X(12).
           05  DOCM-REMARKS               PIC X(120).
           05  DOCM-VESSEL-NAME           PIC X(40).
           05  DOCM-FILLER          PIC X(16).
