      * ==================================================================
      * COPYBOOK : CESB02CV - NORDIC BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB02CV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-INSURED-NAME          PIC X(60).
           05  CESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESB-UPDATED-TS            PIC X(26).
           05  CESB-PERIL-CODE            PIC X(4).
           05  CESB-CONTACT-EMAIL         PIC X(80).
           05  CESB-COUNTRY-CODE          PIC X(2).
           05  CESB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESB-EXPIRY-DATE           PIC 9(8).
           05  CESB-EXPIRY-DATE-R REDEFINES CESB-EXPIRY-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-CREATED-BY            PIC X(12).
           05  CESB-LIEN-FLAG             PIC X.
           05  CESB-FILLER          PIC X(23).
