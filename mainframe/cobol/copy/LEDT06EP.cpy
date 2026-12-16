      * ==================================================================
      * COPYBOOK : LEDT06EP - AMER1TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT06EP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(16).
           05  LEDT-PERIL-CODE            PIC X(4).
           05  LEDT-INSURED-NAME          PIC X(60).
           05  LEDT-UPDATED-TS            PIC X(26).
           05  LEDT-CARGO-CLASS           PIC X(4).
           05  LEDT-VOYAGE-REF            PIC X(16).
           05  LEDT-BROKER-REF            PIC X(14).
           05  LEDT-EXPIRY-DATE           PIC 9(8).
           05  LEDT-EXPIRY-DATE-R REDEFINES LEDT-EXPIRY-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-SURVEYOR-REF          PIC X(12).
           05  LEDT-REMARKS               PIC X(120).
           05  LEDT-LIEN-FLAG             PIC X.
           05  LEDT-LINE-COUNT            PIC S9(9) COMP.
           05  LEDT-EFFECTIVE-DATE        PIC 9(8).
           05  LEDT-EFFECTIVE-DATE-R REDEFINES LEDT-EFFECTIVE-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-FILLER          PIC X(17).
