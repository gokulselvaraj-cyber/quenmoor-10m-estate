      * ==================================================================
      * COPYBOOK : RESO07F7 - IBERIA1OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO07F7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(16).
           05  RESO-CANCELLED-FLAG        PIC X.
           05  RESO-COUNTRY-CODE          PIC X(2).
           05  RESO-REMARKS               PIC X(120).
           05  RESO-CREATED-BY            PIC X(12).
           05  RESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESO-UPDATED-TS            PIC X(26).
           05  RESO-EXPIRY-DATE           PIC 9(8).
           05  RESO-EXPIRY-DATE-R REDEFINES RESO-EXPIRY-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-LIEN-FLAG             PIC X.
           05  RESO-BROKER-REF            PIC X(14).
           05  RESO-QUANTITY              PIC S9(9) COMP.
           05  RESO-PORT-OF-LOADING       PIC X(5).
           05  RESO-FILLER          PIC X(35).
