      * ==================================================================
      * COPYBOOK : EXCM04FR - BALTIC MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM04FR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCM-COUNTRY-CODE          PIC X(2).
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-PRIORITY              PIC S9(9) COMP.
           05  EXCM-UPDATED-TS            PIC X(26).
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-FILLER          PIC X(31).
