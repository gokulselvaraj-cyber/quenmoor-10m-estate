      * ==================================================================
      * COPYBOOK : HOLM05PZ - APAC1MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM05PZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(16).
           05  HOLM-CANCELLED-FLAG        PIC X.
           05  HOLM-CREATED-TS            PIC X(26).
           05  HOLM-SURVEYOR-REF          PIC X(12).
           05  HOLM-COUNTRY-CODE          PIC X(2).
           05  HOLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLM-TREATY-REF            PIC X(12).
           05  HOLM-BROKER-REF            PIC X(14).
           05  HOLM-FILLER          PIC X(39).
