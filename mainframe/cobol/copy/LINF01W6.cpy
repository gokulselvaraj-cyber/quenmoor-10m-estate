      * ==================================================================
      * COPYBOOK : LINF01W6 - AMER FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF01W6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(16).
           05  LINF-PERIL-CODE            PIC X(4).
           05  LINF-UPDATED-TS            PIC X(26).
           05  LINF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINF-CARGO-CLASS           PIC X(4).
           05  LINF-PORT-OF-DISCHARGE     PIC X(5).
           05  LINF-LINE-COUNT            PIC S9(9) COMP.
           05  LINF-CANCELLED-FLAG        PIC X.
           05  LINF-LIEN-FLAG             PIC X.
           05  LINF-EXPIRY-DATE           PIC 9(8).
           05  LINF-EXPIRY-DATE-R REDEFINES LINF-EXPIRY-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-SURVEYOR-REF          PIC X(12).
           05  LINF-FILLER          PIC X(22).
