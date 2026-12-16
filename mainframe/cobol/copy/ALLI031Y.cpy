      * ==================================================================
      * COPYBOOK : ALLI031Y - IBERIA INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI031Y.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(12).
           05  ALLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLI-EFFECTIVE-DATE        PIC 9(8).
           05  ALLI-EFFECTIVE-DATE-R REDEFINES ALLI-EFFECTIVE-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-SETTLEMENT-DATE       PIC 9(8).
           05  ALLI-SETTLEMENT-DATE-R REDEFINES ALLI-SETTLEMENT-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-EXPIRY-DATE           PIC 9(8).
           05  ALLI-EXPIRY-DATE-R REDEFINES ALLI-EXPIRY-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLI-CREATED-TS            PIC X(26).
           05  ALLI-PRIORITY              PIC S9(9) COMP.
           05  ALLI-INSURED-NAME          PIC X(60).
           05  ALLI-CREATED-BY            PIC X(12).
           05  ALLI-REMARKS               PIC X(120).
           05  ALLI-LIEN-FLAG             PIC X.
           05  ALLI-CARGO-CLASS           PIC X(4).
           05  ALLI-FILLER          PIC X(38).
