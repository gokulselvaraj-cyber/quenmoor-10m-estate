      * ==================================================================
      * COPYBOOK : CESC045V - BALTIC CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC045V.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(10).
           05  CESC-CREATED-BY            PIC X(12).
           05  CESC-EFFECTIVE-DATE        PIC 9(8).
           05  CESC-EFFECTIVE-DATE-R REDEFINES CESC-EFFECTIVE-DATE.
               10  CESC-YYYY  PIC 9(4).
               10  CESC-MM    PIC 99.
               10  CESC-DD    PIC 99.
           05  CESC-TREATY-REF            PIC X(12).
           05  CESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESC-REMARKS               PIC X(120).
           05  CESC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESC-PORT-OF-LOADING       PIC X(5).
           05  CESC-LIEN-FLAG             PIC X.
           05  CESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESC-VOYAGE-REF            PIC X(16).
           05  CESC-CANCELLED-FLAG        PIC X.
           05  CESC-CONTACT-EMAIL         PIC X(80).
           05  CESC-FILLER          PIC X(35).
