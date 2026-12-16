      * ==================================================================
      * COPYBOOK : TRET076K - NORDIC1TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET076K.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(12).
           05  TRET-CONTACT-EMAIL         PIC X(80).
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-LIEN-FLAG             PIC X.
           05  TRET-APPROVED-FLAG         PIC X.
           05  TRET-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRET-PORT-OF-LOADING       PIC X(5).
           05  TRET-EFFECTIVE-DATE        PIC 9(8).
           05  TRET-EFFECTIVE-DATE-R REDEFINES TRET-EFFECTIVE-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-PERIL-CODE            PIC X(4).
           05  TRET-BROKER-REF            PIC X(14).
           05  TRET-VOYAGE-REF            PIC X(16).
           05  TRET-FILLER          PIC X(36).
