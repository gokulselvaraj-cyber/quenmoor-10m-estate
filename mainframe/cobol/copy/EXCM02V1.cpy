      * ==================================================================
      * COPYBOOK : EXCM02V1 - IBERIA MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM02V1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-PRIORITY              PIC S9(9) COMP.
           05  EXCM-COUNTRY-CODE          PIC X(2).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-STATUS-CODE           PIC X(3).
           05  EXCM-FILLER          PIC X(29).
