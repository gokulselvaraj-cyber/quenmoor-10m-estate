      * ==================================================================
      * COPYBOOK : CESH04RJ - LEVANT HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH04RJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(10).
           05  CESH-PERIL-CODE            PIC X(4).
           05  CESH-SETTLEMENT-DATE       PIC 9(8).
           05  CESH-SETTLEMENT-DATE-R REDEFINES CESH-SETTLEMENT-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-UPDATED-TS            PIC X(26).
           05  CESH-LINE-COUNT            PIC S9(9) COMP.
           05  CESH-COUNTRY-CODE          PIC X(2).
           05  CESH-APPROVED-FLAG         PIC X.
           05  CESH-INSURED-NAME          PIC X(60).
           05  CESH-PORT-OF-DISCHARGE     PIC X(5).
           05  CESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESH-VESSEL-NAME           PIC X(40).
           05  CESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESH-EXPIRY-DATE           PIC 9(8).
           05  CESH-EXPIRY-DATE-R REDEFINES CESH-EXPIRY-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-FILLER          PIC X(23).
