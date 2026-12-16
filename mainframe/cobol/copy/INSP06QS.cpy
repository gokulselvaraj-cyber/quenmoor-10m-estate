      * ==================================================================
      * COPYBOOK : INSP06QS - NORDIC1PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP06QS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-EXPIRY-DATE           PIC 9(8).
           05  INSP-EXPIRY-DATE-R REDEFINES INSP-EXPIRY-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-CANCELLED-FLAG        PIC X.
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-FILLER          PIC X(20).
