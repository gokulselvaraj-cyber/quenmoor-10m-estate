      * ==================================================================
      * COPYBOOK : SURM0894 - GULF1MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM0894.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(12).
           05  SURM-COUNTRY-CODE          PIC X(2).
           05  SURM-APPROVED-FLAG         PIC X.
           05  SURM-INSURED-NAME          PIC X(60).
           05  SURM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-EXPIRY-DATE           PIC 9(8).
           05  SURM-EXPIRY-DATE-R REDEFINES SURM-EXPIRY-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURM-UPDATED-TS            PIC X(26).
           05  SURM-REMARKS               PIC X(120).
           05  SURM-FILLER          PIC X(32).
