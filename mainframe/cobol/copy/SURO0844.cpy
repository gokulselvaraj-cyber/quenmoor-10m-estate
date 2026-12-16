      * ==================================================================
      * COPYBOOK : SURO0844 - GULF1OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO0844.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(16).
           05  SURO-VESSEL-NAME           PIC X(40).
           05  SURO-UPDATED-TS            PIC X(26).
           05  SURO-EFFECTIVE-DATE        PIC 9(8).
           05  SURO-EFFECTIVE-DATE-R REDEFINES SURO-EFFECTIVE-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-CREATED-BY            PIC X(12).
           05  SURO-VOYAGE-REF            PIC X(16).
           05  SURO-PRIORITY              PIC S9(9) COMP.
           05  SURO-SURVEYOR-REF          PIC X(12).
           05  SURO-BROKER-REF            PIC X(14).
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURO-FILLER          PIC X(20).
