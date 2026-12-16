      * ==================================================================
      * COPYBOOK : BINS05LG - APAC1STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS05LG.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(12).
           05  BINS-CARGO-CLASS           PIC X(4).
           05  BINS-CANCELLED-FLAG        PIC X.
           05  BINS-SURVEYOR-REF          PIC X(12).
           05  BINS-INSURED-NAME          PIC X(60).
           05  BINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINS-LINE-COUNT            PIC S9(9) COMP.
           05  BINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINS-PORT-OF-LOADING       PIC X(5).
           05  BINS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINS-EFFECTIVE-DATE        PIC 9(8).
           05  BINS-EFFECTIVE-DATE-R REDEFINES BINS-EFFECTIVE-DATE.
               10  BINS-YYYY  PIC 9(4).
               10  BINS-MM    PIC 99.
               10  BINS-DD    PIC 99.
           05  BINS-FILLER          PIC X(20).
