      * ==================================================================
      * COPYBOOK : HOLL084N - GULF1LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL084N.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(16).
           05  HOLL-VESSEL-NAME           PIC X(40).
           05  HOLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLL-COUNTRY-CODE          PIC X(2).
           05  HOLL-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLL-CONTACT-EMAIL         PIC X(80).
           05  HOLL-CARGO-CLASS           PIC X(4).
           05  HOLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-EFFECTIVE-DATE        PIC 9(8).
           05  HOLL-EFFECTIVE-DATE-R REDEFINES HOLL-EFFECTIVE-DATE.
               10  HOLL-YYYY  PIC 9(4).
               10  HOLL-MM    PIC 99.
               10  HOLL-DD    PIC 99.
           05  HOLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLL-PORT-OF-LOADING       PIC X(5).
           05  HOLL-FILLER          PIC X(39).
