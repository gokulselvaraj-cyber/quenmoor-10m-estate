      * ==================================================================
      * COPYBOOK : RETT02RW - NORDIC TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT02RW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(16).
           05  RETT-CARGO-CLASS           PIC X(4).
           05  RETT-EFFECTIVE-DATE        PIC 9(8).
           05  RETT-EFFECTIVE-DATE-R REDEFINES RETT-EFFECTIVE-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-APPROVED-FLAG         PIC X.
           05  RETT-CREATED-BY            PIC X(12).
           05  RETT-CREATED-TS            PIC X(26).
           05  RETT-QUANTITY              PIC S9(9) COMP.
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-SETTLEMENT-DATE       PIC 9(8).
           05  RETT-SETTLEMENT-DATE-R REDEFINES RETT-SETTLEMENT-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-FILLER          PIC X(36).
