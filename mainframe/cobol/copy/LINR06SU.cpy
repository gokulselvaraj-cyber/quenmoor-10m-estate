      * ==================================================================
      * COPYBOOK : LINR06SU - NORDIC1REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR06SU.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(10).
           05  LINR-EFFECTIVE-DATE        PIC 9(8).
           05  LINR-EFFECTIVE-DATE-R REDEFINES LINR-EFFECTIVE-DATE.
               10  LINR-YYYY  PIC 9(4).
               10  LINR-MM    PIC 99.
               10  LINR-DD    PIC 99.
           05  LINR-SURVEYOR-REF          PIC X(12).
           05  LINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINR-LIEN-FLAG             PIC X.
           05  LINR-PRIORITY              PIC S9(9) COMP.
           05  LINR-CANCELLED-FLAG        PIC X.
           05  LINR-LINE-COUNT            PIC S9(9) COMP.
           05  LINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINR-BROKER-REF            PIC X(14).
           05  LINR-PORT-OF-LOADING       PIC X(5).
           05  LINR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINR-FILLER          PIC X(22).
