      * ==================================================================
      * COPYBOOK : CLAL03KD - GULF LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL03KD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-TREATY-REF            PIC X(12).
           05  CLAL-EFFECTIVE-DATE        PIC 9(8).
           05  CLAL-EFFECTIVE-DATE-R REDEFINES CLAL-EFFECTIVE-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-SETTLEMENT-DATE       PIC 9(8).
           05  CLAL-SETTLEMENT-DATE-R REDEFINES CLAL-SETTLEMENT-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-FILLER          PIC X(29).
