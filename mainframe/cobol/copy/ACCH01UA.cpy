      * ==================================================================
      * COPYBOOK : ACCH01UA - AMER HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH01UA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(16).
           05  ACCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCH-COUNTRY-CODE          PIC X(2).
           05  ACCH-VOYAGE-REF            PIC X(16).
           05  ACCH-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCH-EXPIRY-DATE           PIC 9(8).
           05  ACCH-EXPIRY-DATE-R REDEFINES ACCH-EXPIRY-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-UPDATED-TS            PIC X(26).
           05  ACCH-REMARKS               PIC X(120).
           05  ACCH-EFFECTIVE-DATE        PIC 9(8).
           05  ACCH-EFFECTIVE-DATE-R REDEFINES ACCH-EFFECTIVE-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCH-FILLER          PIC X(26).
