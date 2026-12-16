      * ==================================================================
      * COPYBOOK : EXCM04J1 - LEVANT MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM04J1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-COUNTRY-CODE          PIC X(2).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-FILLER          PIC X(29).
