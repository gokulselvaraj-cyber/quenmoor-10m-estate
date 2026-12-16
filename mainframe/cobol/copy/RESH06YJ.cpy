      * ==================================================================
      * COPYBOOK : RESH06YJ - NORDIC1HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH06YJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(16).
           05  RESH-LINE-COUNT            PIC S9(9) COMP.
           05  RESH-PORT-OF-LOADING       PIC X(5).
           05  RESH-VESSEL-NAME           PIC X(40).
           05  RESH-EFFECTIVE-DATE        PIC 9(8).
           05  RESH-EFFECTIVE-DATE-R REDEFINES RESH-EFFECTIVE-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-LIEN-FLAG             PIC X.
           05  RESH-SETTLEMENT-DATE       PIC 9(8).
           05  RESH-SETTLEMENT-DATE-R REDEFINES RESH-SETTLEMENT-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-BROKER-REF            PIC X(14).
           05  RESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESH-VOYAGE-REF            PIC X(16).
           05  RESH-FILLER          PIC X(35).
