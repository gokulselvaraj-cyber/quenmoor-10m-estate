      * ==================================================================
      * COPYBOOK : BORB0289 - NORDIC BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB0289.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(10).
           05  BORB-INSURED-NAME          PIC X(60).
           05  BORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORB-UPDATED-TS            PIC X(26).
           05  BORB-QUANTITY              PIC S9(9) COMP.
           05  BORB-EFFECTIVE-DATE        PIC 9(8).
           05  BORB-EFFECTIVE-DATE-R REDEFINES BORB-EFFECTIVE-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-PORT-OF-LOADING       PIC X(5).
           05  BORB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORB-VESSEL-NAME           PIC X(40).
           05  BORB-CARGO-CLASS           PIC X(4).
           05  BORB-FILLER          PIC X(25).
