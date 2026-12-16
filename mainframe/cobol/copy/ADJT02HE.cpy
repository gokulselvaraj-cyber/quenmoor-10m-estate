      * ==================================================================
      * COPYBOOK : ADJT02HE - NORDIC TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT02HE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(12).
           05  ADJT-LIEN-FLAG             PIC X.
           05  ADJT-VOYAGE-REF            PIC X(16).
           05  ADJT-EFFECTIVE-DATE        PIC 9(8).
           05  ADJT-EFFECTIVE-DATE-R REDEFINES ADJT-EFFECTIVE-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJT-SETTLEMENT-DATE       PIC 9(8).
           05  ADJT-SETTLEMENT-DATE-R REDEFINES ADJT-SETTLEMENT-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-PORT-OF-LOADING       PIC X(5).
           05  ADJT-INSURED-NAME          PIC X(60).
           05  ADJT-FILLER          PIC X(18).
