      * ==================================================================
      * COPYBOOK : SALO00NX - EMEA OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO00NX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(12).
           05  SALO-EFFECTIVE-DATE        PIC 9(8).
           05  SALO-EFFECTIVE-DATE-R REDEFINES SALO-EFFECTIVE-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-EXPIRY-DATE           PIC 9(8).
           05  SALO-EXPIRY-DATE-R REDEFINES SALO-EXPIRY-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALO-PORT-OF-DISCHARGE     PIC X(5).
           05  SALO-TREATY-REF            PIC X(12).
           05  SALO-INSURED-NAME          PIC X(60).
           05  SALO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-CREATED-BY            PIC X(12).
           05  SALO-PRIORITY              PIC S9(9) COMP.
           05  SALO-UPDATED-TS            PIC X(26).
           05  SALO-FILLER          PIC X(37).
