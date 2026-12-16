      * ==================================================================
      * COPYBOOK : ENDB07YT - GULF1BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB07YT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(16).
           05  ENDB-TREATY-REF            PIC X(12).
           05  ENDB-REMARKS               PIC X(120).
           05  ENDB-EXPIRY-DATE           PIC 9(8).
           05  ENDB-EXPIRY-DATE-R REDEFINES ENDB-EXPIRY-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDB-EFFECTIVE-DATE        PIC 9(8).
           05  ENDB-EFFECTIVE-DATE-R REDEFINES ENDB-EFFECTIVE-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-UPDATED-TS            PIC X(26).
           05  ENDB-PRIORITY              PIC S9(9) COMP.
           05  ENDB-CARGO-CLASS           PIC X(4).
           05  ENDB-LIEN-FLAG             PIC X.
           05  ENDB-FILLER          PIC X(21).
