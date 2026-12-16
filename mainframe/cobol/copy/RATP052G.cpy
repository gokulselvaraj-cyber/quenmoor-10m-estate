      * ==================================================================
      * COPYBOOK : RATP052G - EMEA1PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP052G.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(12).
           05  RATP-SURVEYOR-REF          PIC X(12).
           05  RATP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-CREATED-BY            PIC X(12).
           05  RATP-COUNTRY-CODE          PIC X(2).
           05  RATP-BROKER-REF            PIC X(14).
           05  RATP-PRIORITY              PIC S9(9) COMP.
           05  RATP-LIEN-FLAG             PIC X.
           05  RATP-APPROVED-FLAG         PIC X.
           05  RATP-VOYAGE-REF            PIC X(16).
           05  RATP-EFFECTIVE-DATE        PIC 9(8).
           05  RATP-EFFECTIVE-DATE-R REDEFINES RATP-EFFECTIVE-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-EXPIRY-DATE           PIC 9(8).
           05  RATP-EXPIRY-DATE-R REDEFINES RATP-EXPIRY-DATE.
               10  RATP-YYYY  PIC 9(4).
               10  RATP-MM    PIC 99.
               10  RATP-DD    PIC 99.
           05  RATP-FILLER          PIC X(32).
