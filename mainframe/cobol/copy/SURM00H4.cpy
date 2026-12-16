      * ==================================================================
      * COPYBOOK : SURM00H4 - MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM00H4.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(16).
           05  SURM-COUNTRY-CODE          PIC X(2).
           05  SURM-EFFECTIVE-DATE        PIC 9(8).
           05  SURM-EFFECTIVE-DATE-R REDEFINES SURM-EFFECTIVE-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-STATUS-CODE           PIC X(3).
           05  SURM-CARGO-CLASS           PIC X(4).
           05  SURM-VOYAGE-REF            PIC X(16).
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-FILLER          PIC X(32).
