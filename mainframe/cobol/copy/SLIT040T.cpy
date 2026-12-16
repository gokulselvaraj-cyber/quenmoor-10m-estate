      * ==================================================================
      * COPYBOOK : SLIT040T - BALTIC TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT040T.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(16).
           05  SLIT-APPROVED-FLAG         PIC X.
           05  SLIT-SETTLEMENT-DATE       PIC 9(8).
           05  SLIT-SETTLEMENT-DATE-R REDEFINES SLIT-SETTLEMENT-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-PORT-OF-LOADING       PIC X(5).
           05  SLIT-EXPIRY-DATE           PIC 9(8).
           05  SLIT-EXPIRY-DATE-R REDEFINES SLIT-EXPIRY-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-CREATED-TS            PIC X(26).
           05  SLIT-EFFECTIVE-DATE        PIC 9(8).
           05  SLIT-EFFECTIVE-DATE-R REDEFINES SLIT-EFFECTIVE-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-FILLER          PIC X(21).
