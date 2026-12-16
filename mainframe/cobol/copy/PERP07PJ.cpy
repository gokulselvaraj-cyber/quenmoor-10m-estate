      * ==================================================================
      * COPYBOOK : PERP07PJ - IBERIA1PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP07PJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(16).
           05  PERP-INSURED-NAME          PIC X(60).
           05  PERP-SETTLEMENT-DATE       PIC 9(8).
           05  PERP-SETTLEMENT-DATE-R REDEFINES PERP-SETTLEMENT-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-EXPIRY-DATE           PIC 9(8).
           05  PERP-EXPIRY-DATE-R REDEFINES PERP-EXPIRY-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-APPROVED-FLAG         PIC X.
           05  PERP-QUANTITY              PIC S9(9) COMP.
           05  PERP-EFFECTIVE-DATE        PIC 9(8).
           05  PERP-EFFECTIVE-DATE-R REDEFINES PERP-EFFECTIVE-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-CREATED-TS            PIC X(26).
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-BROKER-REF            PIC X(14).
           05  PERP-CREATED-BY            PIC X(12).
           05  PERP-STATUS-CODE           PIC X(3).
           05  PERP-FILLER          PIC X(23).
