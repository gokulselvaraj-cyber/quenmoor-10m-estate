      * ==================================================================
      * COPYBOOK : DOCR05Y0 - APAC1REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR05Y0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(12).
           05  DOCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-SETTLEMENT-DATE       PIC 9(8).
           05  DOCR-SETTLEMENT-DATE-R REDEFINES DOCR-SETTLEMENT-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-COUNTRY-CODE          PIC X(2).
           05  DOCR-EFFECTIVE-DATE        PIC 9(8).
           05  DOCR-EFFECTIVE-DATE-R REDEFINES DOCR-EFFECTIVE-DATE.
               10  DOCR-YYYY  PIC 9(4).
               10  DOCR-MM    PIC 99.
               10  DOCR-DD    PIC 99.
           05  DOCR-LINE-COUNT            PIC S9(9) COMP.
           05  DOCR-REMARKS               PIC X(120).
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCR-FILLER          PIC X(16).
