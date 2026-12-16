      * ==================================================================
      * COPYBOOK : SURM06L4 - AMER1MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM06L4.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(12).
           05  SURM-INSURED-NAME          PIC X(60).
           05  SURM-CREATED-TS            PIC X(26).
           05  SURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURM-BROKER-REF            PIC X(14).
           05  SURM-VOYAGE-REF            PIC X(16).
           05  SURM-PRIORITY              PIC S9(9) COMP.
           05  SURM-UPDATED-TS            PIC X(26).
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-QUANTITY              PIC S9(9) COMP.
           05  SURM-COUNTRY-CODE          PIC X(2).
           05  SURM-CANCELLED-FLAG        PIC X.
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-FILLER          PIC X(32).
