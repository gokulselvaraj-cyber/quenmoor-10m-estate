      * ==================================================================
      * COPYBOOK : WART06IN - AMER1TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART06IN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(16).
           05  WART-LIEN-FLAG             PIC X.
           05  WART-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WART-LINE-COUNT            PIC S9(9) COMP.
           05  WART-SURVEYOR-REF          PIC X(12).
           05  WART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WART-EFFECTIVE-DATE        PIC 9(8).
           05  WART-EFFECTIVE-DATE-R REDEFINES WART-EFFECTIVE-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WART-FILLER          PIC X(39).
