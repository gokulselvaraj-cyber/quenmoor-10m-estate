      * ==================================================================
      * COPYBOOK : CARM046W - BALTIC MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM046W.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(10).
           05  CARM-CREATED-BY            PIC X(12).
           05  CARM-APPROVED-FLAG         PIC X.
           05  CARM-QUANTITY              PIC S9(9) COMP.
           05  CARM-CREATED-TS            PIC X(26).
           05  CARM-CONTACT-EMAIL         PIC X(80).
           05  CARM-PERIL-CODE            PIC X(4).
           05  CARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARM-EXPIRY-DATE           PIC 9(8).
           05  CARM-EXPIRY-DATE-R REDEFINES CARM-EXPIRY-DATE.
               10  CARM-YYYY  PIC 9(4).
               10  CARM-MM    PIC 99.
               10  CARM-DD    PIC 99.
           05  CARM-CANCELLED-FLAG        PIC X.
           05  CARM-INSURED-NAME          PIC X(60).
           05  CARM-FILLER          PIC X(24).
