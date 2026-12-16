      * ==================================================================
      * COPYBOOK : BINM08A4 - GULF1MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM08A4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(16).
           05  BINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINM-UPDATED-TS            PIC X(26).
           05  BINM-VESSEL-NAME           PIC X(40).
           05  BINM-CANCELLED-FLAG        PIC X.
           05  BINM-TREATY-REF            PIC X(12).
           05  BINM-BROKER-REF            PIC X(14).
           05  BINM-REMARKS               PIC X(120).
           05  BINM-STATUS-CODE           PIC X(3).
           05  BINM-VOYAGE-REF            PIC X(16).
           05  BINM-PORT-OF-DISCHARGE     PIC X(5).
           05  BINM-FILLER          PIC X(20).
