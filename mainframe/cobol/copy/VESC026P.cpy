      * ==================================================================
      * COPYBOOK : VESC026P - AMER CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC026P.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(16).
           05  VESC-VOYAGE-REF            PIC X(16).
           05  VESC-CREATED-BY            PIC X(12).
           05  VESC-UPDATED-TS            PIC X(26).
           05  VESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESC-REMARKS               PIC X(120).
           05  VESC-EXPIRY-DATE           PIC 9(8).
           05  VESC-EXPIRY-DATE-R REDEFINES VESC-EXPIRY-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-STATUS-CODE           PIC X(3).
           05  VESC-INSURED-NAME          PIC X(60).
           05  VESC-FILLER          PIC X(17).
