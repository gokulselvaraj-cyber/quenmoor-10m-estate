      * ==================================================================
      * COPYBOOK : RETF004W - FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF004W.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(12).
           05  RETF-COUNTRY-CODE          PIC X(2).
           05  RETF-EFFECTIVE-DATE        PIC 9(8).
           05  RETF-EFFECTIVE-DATE-R REDEFINES RETF-EFFECTIVE-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-SURVEYOR-REF          PIC X(12).
           05  RETF-QUANTITY              PIC S9(9) COMP.
           05  RETF-REMARKS               PIC X(120).
           05  RETF-UPDATED-TS            PIC X(26).
           05  RETF-PORT-OF-LOADING       PIC X(5).
           05  RETF-FILLER          PIC X(24).
