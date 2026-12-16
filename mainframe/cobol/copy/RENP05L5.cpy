      * ==================================================================
      * COPYBOOK : RENP05L5 - APAC1PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP05L5.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(12).
           05  RENP-LIEN-FLAG             PIC X.
           05  RENP-LINE-COUNT            PIC S9(9) COMP.
           05  RENP-EFFECTIVE-DATE        PIC 9(8).
           05  RENP-EFFECTIVE-DATE-R REDEFINES RENP-EFFECTIVE-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-PORT-OF-LOADING       PIC X(5).
           05  RENP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENP-CONTACT-EMAIL         PIC X(80).
           05  RENP-EXPIRY-DATE           PIC 9(8).
           05  RENP-EXPIRY-DATE-R REDEFINES RENP-EXPIRY-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENP-UPDATED-TS            PIC X(26).
           05  RENP-SURVEYOR-REF          PIC X(12).
           05  RENP-FILLER          PIC X(33).
