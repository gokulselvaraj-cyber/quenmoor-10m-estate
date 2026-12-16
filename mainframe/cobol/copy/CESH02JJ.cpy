      * ==================================================================
      * COPYBOOK : CESH02JJ - NORDIC HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH02JJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(10).
           05  CESH-CREATED-TS            PIC X(26).
           05  CESH-VOYAGE-REF            PIC X(16).
           05  CESH-PERIL-CODE            PIC X(4).
           05  CESH-SETTLEMENT-DATE       PIC 9(8).
           05  CESH-SETTLEMENT-DATE-R REDEFINES CESH-SETTLEMENT-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-LIEN-FLAG             PIC X.
           05  CESH-EFFECTIVE-DATE        PIC 9(8).
           05  CESH-EFFECTIVE-DATE-R REDEFINES CESH-EFFECTIVE-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-UPDATED-TS            PIC X(26).
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-PORT-OF-LOADING       PIC X(5).
           05  CESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESH-EXPIRY-DATE           PIC 9(8).
           05  CESH-EXPIRY-DATE-R REDEFINES CESH-EXPIRY-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-FILLER          PIC X(23).
