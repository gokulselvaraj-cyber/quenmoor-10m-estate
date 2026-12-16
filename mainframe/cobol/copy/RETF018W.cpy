      * ==================================================================
      * COPYBOOK : RETF018W - APAC FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF018W.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(16).
           05  RETF-SETTLEMENT-DATE       PIC 9(8).
           05  RETF-SETTLEMENT-DATE-R REDEFINES RETF-SETTLEMENT-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-CREATED-BY            PIC X(12).
           05  RETF-SURVEYOR-REF          PIC X(12).
           05  RETF-CARGO-CLASS           PIC X(4).
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETF-COUNTRY-CODE          PIC X(2).
           05  RETF-FILLER          PIC X(24).
