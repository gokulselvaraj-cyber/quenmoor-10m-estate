      * ==================================================================
      * COPYBOOK : SURP0164 - APAC PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP0164.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(10).
           05  SURP-COUNTRY-CODE          PIC X(2).
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-CREATED-TS            PIC X(26).
           05  SURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURP-SURVEYOR-REF          PIC X(12).
           05  SURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURP-UPDATED-TS            PIC X(26).
           05  SURP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURP-FILLER          PIC X(20).
