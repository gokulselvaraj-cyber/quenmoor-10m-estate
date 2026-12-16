      * ==================================================================
      * COPYBOOK : STAC07EL - IBERIA1CARGO STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAC07EL.
           05  STAC-REC-TYPE        PIC X(2).
           05  STAC-STATEMENT-NO          PIC X(12).
           05  STAC-CARGO-REF             PIC X(16).
           05  STAC-VESSEL-NAME           PIC X(40).
           05  STAC-PRIORITY              PIC S9(9) COMP.
           05  STAC-EFFECTIVE-DATE        PIC 9(8).
           05  STAC-EFFECTIVE-DATE-R REDEFINES STAC-EFFECTIVE-DATE.
               10  STAC-YYYY  PIC 9(4).
               10  STAC-MM    PIC 99.
               10  STAC-DD    PIC 99.
           05  STAC-QUANTITY              PIC S9(9) COMP.
           05  STAC-REMARKS               PIC X(120).
           05  STAC-SETTLEMENT-DATE       PIC 9(8).
           05  STAC-SETTLEMENT-DATE-R REDEFINES STAC-SETTLEMENT-DATE.
               10  STAC-YYYY  PIC 9(4).
               10  STAC-MM    PIC 99.
               10  STAC-DD    PIC 99.
           05  STAC-STATUS-CODE           PIC X(3).
           05  STAC-FILLER          PIC X(37).
