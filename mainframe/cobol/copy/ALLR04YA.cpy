      * ==================================================================
      * COPYBOOK : ALLR04YA - LEVANT REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR04YA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(16).
           05  ALLR-CURRENCY-CODE         PIC X(3).
           05  ALLR-COUNTRY-CODE          PIC X(2).
           05  ALLR-LIEN-FLAG             PIC X.
           05  ALLR-INSURED-NAME          PIC X(60).
           05  ALLR-SURVEYOR-REF          PIC X(12).
           05  ALLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLR-UPDATED-TS            PIC X(26).
           05  ALLR-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLR-CREATED-TS            PIC X(26).
           05  ALLR-CONTACT-EMAIL         PIC X(80).
           05  ALLR-BROKER-REF            PIC X(14).
           05  ALLR-EXPIRY-DATE           PIC 9(8).
           05  ALLR-EXPIRY-DATE-R REDEFINES ALLR-EXPIRY-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-FILLER          PIC X(26).
