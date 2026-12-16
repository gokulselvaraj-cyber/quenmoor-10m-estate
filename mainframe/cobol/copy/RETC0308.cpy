      * ==================================================================
      * COPYBOOK : RETC0308 - IBERIA CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC0308.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(10).
           05  RETC-PRIORITY              PIC S9(9) COMP.
           05  RETC-LIEN-FLAG             PIC X.
           05  RETC-CREATED-BY            PIC X(12).
           05  RETC-REMARKS               PIC X(120).
           05  RETC-PERIL-CODE            PIC X(4).
           05  RETC-CREATED-TS            PIC X(26).
           05  RETC-VOYAGE-REF            PIC X(16).
           05  RETC-TREATY-REF            PIC X(12).
           05  RETC-APPROVED-FLAG         PIC X.
           05  RETC-SETTLEMENT-DATE       PIC 9(8).
           05  RETC-SETTLEMENT-DATE-R REDEFINES RETC-SETTLEMENT-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-FILLER          PIC X(24).
