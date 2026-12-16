      * ==================================================================
      * COPYBOOK : EXCM06R1 - NORDIC1MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM06R1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-UPDATED-TS            PIC X(26).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-FILLER          PIC X(29).
