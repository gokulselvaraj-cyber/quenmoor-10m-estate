      * ==================================================================
      * COPYBOOK : INSM01MR - APAC MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM01MR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-SETTLEMENT-DATE       PIC 9(8).
           05  INSM-SETTLEMENT-DATE-R REDEFINES INSM-SETTLEMENT-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(19).
