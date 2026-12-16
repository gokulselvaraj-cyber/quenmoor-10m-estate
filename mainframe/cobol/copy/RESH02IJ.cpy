      * ==================================================================
      * COPYBOOK : RESH02IJ - NORDIC HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH02IJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(12).
           05  RESH-CANCELLED-FLAG        PIC X.
           05  RESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESH-SETTLEMENT-DATE       PIC 9(8).
           05  RESH-SETTLEMENT-DATE-R REDEFINES RESH-SETTLEMENT-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-CREATED-TS            PIC X(26).
           05  RESH-PORT-OF-LOADING       PIC X(5).
           05  RESH-LINE-COUNT            PIC S9(9) COMP.
           05  RESH-TREATY-REF            PIC X(12).
           05  RESH-CARGO-CLASS           PIC X(4).
           05  RESH-APPROVED-FLAG         PIC X.
           05  RESH-CONTACT-EMAIL         PIC X(80).
           05  RESH-UPDATED-TS            PIC X(26).
           05  RESH-FILLER          PIC X(35).
