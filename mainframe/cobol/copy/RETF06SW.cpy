      * ==================================================================
      * COPYBOOK : RETF06SW - NORDIC1FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF06SW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(12).
           05  RETF-TREATY-REF            PIC X(12).
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-EFFECTIVE-DATE        PIC 9(8).
           05  RETF-EFFECTIVE-DATE-R REDEFINES RETF-EFFECTIVE-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-CARGO-CLASS           PIC X(4).
           05  RETF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETF-STATUS-CODE           PIC X(3).
           05  RETF-EXPIRY-DATE           PIC 9(8).
           05  RETF-EXPIRY-DATE-R REDEFINES RETF-EXPIRY-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-CANCELLED-FLAG        PIC X.
           05  RETF-CURRENCY-CODE         PIC X(3).
           05  RETF-APPROVED-FLAG         PIC X.
           05  RETF-FILLER          PIC X(24).
