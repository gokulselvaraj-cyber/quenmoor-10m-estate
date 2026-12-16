      * ==================================================================
      * COPYBOOK : ACCM007Y - MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM007Y.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(12).
           05  ACCM-SETTLEMENT-DATE       PIC 9(8).
           05  ACCM-SETTLEMENT-DATE-R REDEFINES ACCM-SETTLEMENT-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-UPDATED-TS            PIC X(26).
           05  ACCM-COUNTRY-CODE          PIC X(2).
           05  ACCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCM-CONTACT-EMAIL         PIC X(80).
           05  ACCM-SURVEYOR-REF          PIC X(12).
           05  ACCM-VESSEL-NAME           PIC X(40).
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-CREATED-BY            PIC X(12).
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-FILLER          PIC X(38).
