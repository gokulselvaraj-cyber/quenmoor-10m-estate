      * ==================================================================
      * COPYBOOK : RETT027W - AMER TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT027W.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(12).
           05  RETT-VESSEL-NAME           PIC X(40).
           05  RETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETT-PORT-OF-DISCHARGE     PIC X(5).
           05  RETT-EXPIRY-DATE           PIC 9(8).
           05  RETT-EXPIRY-DATE-R REDEFINES RETT-EXPIRY-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-LINE-COUNT            PIC S9(9) COMP.
           05  RETT-UPDATED-TS            PIC X(26).
           05  RETT-EFFECTIVE-DATE        PIC 9(8).
           05  RETT-EFFECTIVE-DATE-R REDEFINES RETT-EFFECTIVE-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-SETTLEMENT-DATE       PIC 9(8).
           05  RETT-SETTLEMENT-DATE-R REDEFINES RETT-SETTLEMENT-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-REMARKS               PIC X(120).
           05  RETT-FILLER          PIC X(36).
