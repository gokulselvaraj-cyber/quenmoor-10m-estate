      * ==================================================================
      * COPYBOOK : SLIL05N5 - APAC1LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL05N5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(10).
           05  SLIL-INSURED-NAME          PIC X(60).
           05  SLIL-EXPIRY-DATE           PIC 9(8).
           05  SLIL-EXPIRY-DATE-R REDEFINES SLIL-EXPIRY-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-VESSEL-NAME           PIC X(40).
           05  SLIL-CURRENCY-CODE         PIC X(3).
           05  SLIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIL-COUNTRY-CODE          PIC X(2).
           05  SLIL-SURVEYOR-REF          PIC X(12).
           05  SLIL-STATUS-CODE           PIC X(3).
           05  SLIL-LIEN-FLAG             PIC X.
           05  SLIL-UPDATED-TS            PIC X(26).
           05  SLIL-PRIORITY              PIC S9(9) COMP.
           05  SLIL-FILLER          PIC X(33).
