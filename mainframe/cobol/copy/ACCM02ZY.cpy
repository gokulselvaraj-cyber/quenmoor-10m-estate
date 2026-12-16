      * ==================================================================
      * COPYBOOK : ACCM02ZY - IBERIA MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM02ZY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(16).
           05  ACCM-TREATY-REF            PIC X(12).
           05  ACCM-CARGO-CLASS           PIC X(4).
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-UPDATED-TS            PIC X(26).
           05  ACCM-APPROVED-FLAG         PIC X.
           05  ACCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCM-EXPIRY-DATE           PIC 9(8).
           05  ACCM-EXPIRY-DATE-R REDEFINES ACCM-EXPIRY-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-FILLER          PIC X(38).
