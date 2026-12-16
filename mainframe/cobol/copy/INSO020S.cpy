      * ==================================================================
      * COPYBOOK : INSO020S - AMER OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO020S.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-UPDATED-TS            PIC X(26).
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-EXPIRY-DATE           PIC 9(8).
           05  INSO-EXPIRY-DATE-R REDEFINES INSO-EXPIRY-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-FILLER          PIC X(20).
