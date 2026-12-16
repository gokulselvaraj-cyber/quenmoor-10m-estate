      * ==================================================================
      * COPYBOOK : BINR03K4 - GULF REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR03K4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(10).
           05  BINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINR-PORT-OF-LOADING       PIC X(5).
           05  BINR-SURVEYOR-REF          PIC X(12).
           05  BINR-CANCELLED-FLAG        PIC X.
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-VOYAGE-REF            PIC X(16).
           05  BINR-STATUS-CODE           PIC X(3).
           05  BINR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINR-LIEN-FLAG             PIC X.
           05  BINR-EFFECTIVE-DATE        PIC 9(8).
           05  BINR-EFFECTIVE-DATE-R REDEFINES BINR-EFFECTIVE-DATE.
               10  BINR-YYYY  PIC 9(4).
               10  BINR-MM    PIC 99.
               10  BINR-DD    PIC 99.
           05  BINR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINR-FILLER          PIC X(20).
