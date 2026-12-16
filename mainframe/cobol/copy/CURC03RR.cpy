      * ==================================================================
      * COPYBOOK : CURC03RR - GULF CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC03RR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(12).
           05  CURC-CURRENCY-CODE         PIC X(3).
           05  CURC-PORT-OF-LOADING       PIC X(5).
           05  CURC-EXPIRY-DATE           PIC 9(8).
           05  CURC-EXPIRY-DATE-R REDEFINES CURC-EXPIRY-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-APPROVED-FLAG         PIC X.
           05  CURC-LIEN-FLAG             PIC X.
           05  CURC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURC-SURVEYOR-REF          PIC X(12).
           05  CURC-EFFECTIVE-DATE        PIC 9(8).
           05  CURC-EFFECTIVE-DATE-R REDEFINES CURC-EFFECTIVE-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-FILLER          PIC X(31).
