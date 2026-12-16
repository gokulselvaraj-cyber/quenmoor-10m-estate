      * ==================================================================
      * COPYBOOK : PREP000H - PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP000H.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-LIEN-FLAG             PIC X.
           05  PREP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-SURVEYOR-REF          PIC X(12).
           05  PREP-SETTLEMENT-DATE       PIC 9(8).
           05  PREP-SETTLEMENT-DATE-R REDEFINES PREP-SETTLEMENT-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-CARGO-CLASS           PIC X(4).
           05  PREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREP-PORT-OF-LOADING       PIC X(5).
           05  PREP-CANCELLED-FLAG        PIC X.
           05  PREP-FILLER          PIC X(33).
