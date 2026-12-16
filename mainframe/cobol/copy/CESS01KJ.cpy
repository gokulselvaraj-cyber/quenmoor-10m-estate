      * ==================================================================
      * COPYBOOK : CESS01KJ - APAC STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS01KJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(10).
           05  CESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESS-PERIL-CODE            PIC X(4).
           05  CESS-EXPIRY-DATE           PIC 9(8).
           05  CESS-EXPIRY-DATE-R REDEFINES CESS-EXPIRY-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-VOYAGE-REF            PIC X(16).
           05  CESS-CANCELLED-FLAG        PIC X.
           05  CESS-UPDATED-TS            PIC X(26).
           05  CESS-COUNTRY-CODE          PIC X(2).
           05  CESS-PRIORITY              PIC S9(9) COMP.
           05  CESS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESS-EFFECTIVE-DATE        PIC 9(8).
           05  CESS-EFFECTIVE-DATE-R REDEFINES CESS-EFFECTIVE-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-SETTLEMENT-DATE       PIC 9(8).
           05  CESS-SETTLEMENT-DATE-R REDEFINES CESS-SETTLEMENT-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-FILLER          PIC X(35).
