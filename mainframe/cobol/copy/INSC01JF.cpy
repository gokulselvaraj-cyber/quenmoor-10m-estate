      * ==================================================================
      * COPYBOOK : INSC01JF - APAC CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC01JF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-INSURED-NAME          PIC X(60).
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-FILLER          PIC X(19).
