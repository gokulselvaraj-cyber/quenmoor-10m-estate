      * ==================================================================
      * COPYBOOK : DEDF04L7 - LEVANT FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF04L7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(12).
           05  DEDF-COUNTRY-CODE          PIC X(2).
           05  DEDF-TREATY-REF            PIC X(12).
           05  DEDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-CARGO-CLASS           PIC X(4).
           05  DEDF-SURVEYOR-REF          PIC X(12).
           05  DEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDF-FILLER          PIC X(35).
