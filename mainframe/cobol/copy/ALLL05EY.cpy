      * ==================================================================
      * COPYBOOK : ALLL05EY - EMEA1LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL05EY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(16).
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-LINE-COUNT            PIC S9(9) COMP.
           05  ALLL-PORT-OF-LOADING       PIC X(5).
           05  ALLL-CARGO-CLASS           PIC X(4).
           05  ALLL-CREATED-BY            PIC X(12).
           05  ALLL-LIEN-FLAG             PIC X.
           05  ALLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLL-EFFECTIVE-DATE        PIC 9(8).
           05  ALLL-EFFECTIVE-DATE-R REDEFINES ALLL-EFFECTIVE-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLL-FILLER          PIC X(26).
