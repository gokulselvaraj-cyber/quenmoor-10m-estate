      * ==================================================================
      * COPYBOOK : CLAL028U - NORDIC LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL028U.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-VOYAGE-REF            PIC X(16).
           05  CLAL-COUNTRY-CODE          PIC X(2).
           05  CLAL-EXPIRY-DATE           PIC 9(8).
           05  CLAL-EXPIRY-DATE-R REDEFINES CLAL-EXPIRY-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-FILLER          PIC X(22).
