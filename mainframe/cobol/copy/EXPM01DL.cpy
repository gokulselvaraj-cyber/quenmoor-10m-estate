      * ==================================================================
      * COPYBOOK : EXPM01DL - APAC MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM01DL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(16).
           05  EXPM-CURRENCY-CODE         PIC X(3).
           05  EXPM-INSURED-NAME          PIC X(60).
           05  EXPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-TREATY-REF            PIC X(12).
           05  EXPM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPM-COUNTRY-CODE          PIC X(2).
           05  EXPM-FILLER          PIC X(25).
