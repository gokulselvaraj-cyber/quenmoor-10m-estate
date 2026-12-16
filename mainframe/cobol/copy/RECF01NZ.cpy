      * ==================================================================
      * COPYBOOK : RECF01NZ - APAC FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF01NZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(10).
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-REMARKS               PIC X(120).
           05  RECF-VOYAGE-REF            PIC X(16).
           05  RECF-EXPIRY-DATE           PIC 9(8).
           05  RECF-EXPIRY-DATE-R REDEFINES RECF-EXPIRY-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-UPDATED-TS            PIC X(26).
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-FILLER          PIC X(39).
