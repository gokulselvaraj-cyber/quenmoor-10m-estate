      * ==================================================================
      * COPYBOOK : MANR02NB - NORDIC REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR02NB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(16).
           05  MANR-PORT-OF-LOADING       PIC X(5).
           05  MANR-TREATY-REF            PIC X(12).
           05  MANR-CREATED-BY            PIC X(12).
           05  MANR-UPDATED-TS            PIC X(26).
           05  MANR-CONTACT-EMAIL         PIC X(80).
           05  MANR-EFFECTIVE-DATE        PIC 9(8).
           05  MANR-EFFECTIVE-DATE-R REDEFINES MANR-EFFECTIVE-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-PORT-OF-DISCHARGE     PIC X(5).
           05  MANR-LINE-COUNT            PIC S9(9) COMP.
           05  MANR-SURVEYOR-REF          PIC X(12).
           05  MANR-FILLER          PIC X(39).
