      * ==================================================================
      * COPYBOOK : MANL00VZ - EMEA LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL00VZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(16).
           05  MANL-SETTLEMENT-DATE       PIC 9(8).
           05  MANL-SETTLEMENT-DATE-R REDEFINES MANL-SETTLEMENT-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-QUANTITY              PIC S9(9) COMP.
           05  MANL-LIEN-FLAG             PIC X.
           05  MANL-PERIL-CODE            PIC X(4).
           05  MANL-EFFECTIVE-DATE        PIC 9(8).
           05  MANL-EFFECTIVE-DATE-R REDEFINES MANL-EFFECTIVE-DATE.
               10  MANL-YYYY  PIC 9(4).
               10  MANL-MM    PIC 99.
               10  MANL-DD    PIC 99.
           05  MANL-BROKER-REF            PIC X(14).
           05  MANL-CREATED-TS            PIC X(26).
           05  MANL-CONTACT-EMAIL         PIC X(80).
           05  MANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANL-PORT-OF-DISCHARGE     PIC X(5).
           05  MANL-FILLER          PIC X(39).
