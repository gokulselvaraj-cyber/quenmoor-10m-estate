      * ==================================================================
      * COPYBOOK : EXCM027R - AMER MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM027R.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-CANCELLED-FLAG        PIC X.
           05  EXCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(31).
