      * ==================================================================
      * COPYBOOK : RESF00PJ - EMEA FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF00PJ.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(12).
           05  RESF-CREATED-BY            PIC X(12).
           05  RESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-SETTLEMENT-DATE       PIC 9(8).
           05  RESF-SETTLEMENT-DATE-R REDEFINES RESF-SETTLEMENT-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-BROKER-REF            PIC X(14).
           05  RESF-REMARKS               PIC X(120).
           05  RESF-SURVEYOR-REF          PIC X(12).
           05  RESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESF-CREATED-TS            PIC X(26).
           05  RESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESF-CANCELLED-FLAG        PIC X.
           05  RESF-EFFECTIVE-DATE        PIC 9(8).
           05  RESF-EFFECTIVE-DATE-R REDEFINES RESF-EFFECTIVE-DATE.
               10  RESF-YYYY  PIC 9(4).
               10  RESF-MM    PIC 99.
               10  RESF-DD    PIC 99.
           05  RESF-INSURED-NAME          PIC X(60).
           05  RESF-FILLER          PIC X(23).
