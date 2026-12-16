      * ==================================================================
      * COPYBOOK : STAC02EL - NORDIC CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC02EL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(12).
           05  STAC-EFFECTIVE-DATE        PIC 9(8).
           05  STAC-EFFECTIVE-DATE-R REDEFINES STAC-EFFECTIVE-DATE.
               10  STAC-YYYY  PIC 9(4).
               10  STAC-MM    PIC 99.
               10  STAC-DD    PIC 99.
           05  STAC-PORT-OF-DISCHARGE     PIC X(5).
           05  STAC-BROKER-REF            PIC X(14).
           05  STAC-PERIL-CODE            PIC X(4).
           05  STAC-VESSEL-NAME           PIC X(40).
           05  STAC-LINE-COUNT            PIC S9(9) COMP.
           05  STAC-APPROVED-FLAG         PIC X.
           05  STAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAC-INSURED-NAME          PIC X(60).
           05  STAC-TREATY-REF            PIC X(12).
           05  STAC-FILLER          PIC X(37).
