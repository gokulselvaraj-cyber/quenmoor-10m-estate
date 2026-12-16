      * ==================================================================
      * COPYBOOK : SURT06TG - NORDIC1TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT06TG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(12).
           05  SURT-BROKER-REF            PIC X(14).
           05  SURT-EXPIRY-DATE           PIC 9(8).
           05  SURT-EXPIRY-DATE-R REDEFINES SURT-EXPIRY-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURT-CREATED-BY            PIC X(12).
           05  SURT-STATUS-CODE           PIC X(3).
           05  SURT-SETTLEMENT-DATE       PIC 9(8).
           05  SURT-SETTLEMENT-DATE-R REDEFINES SURT-SETTLEMENT-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-EFFECTIVE-DATE        PIC 9(8).
           05  SURT-EFFECTIVE-DATE-R REDEFINES SURT-EFFECTIVE-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-APPROVED-FLAG         PIC X.
           05  SURT-QUANTITY              PIC S9(9) COMP.
           05  SURT-UPDATED-TS            PIC X(26).
           05  SURT-PORT-OF-LOADING       PIC X(5).
           05  SURT-FILLER          PIC X(20).
