      * ==================================================================
      * COPYBOOK : CEST00LJ - EMEA TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST00LJ.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(12).
           05  CEST-CREATED-BY            PIC X(12).
           05  CEST-VESSEL-NAME           PIC X(40).
           05  CEST-REMARKS               PIC X(120).
           05  CEST-CREATED-TS            PIC X(26).
           05  CEST-CONTACT-EMAIL         PIC X(80).
           05  CEST-VOYAGE-REF            PIC X(16).
           05  CEST-BROKER-REF            PIC X(14).
           05  CEST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CEST-EFFECTIVE-DATE        PIC 9(8).
           05  CEST-EFFECTIVE-DATE-R REDEFINES CEST-EFFECTIVE-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-LIEN-FLAG             PIC X.
           05  CEST-INSURED-NAME          PIC X(60).
           05  CEST-LINE-COUNT            PIC S9(9) COMP.
           05  CEST-FILLER          PIC X(23).
