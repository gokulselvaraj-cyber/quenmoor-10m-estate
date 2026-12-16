      * ==================================================================
      * COPYBOOK : ADJT06DE - AMER1TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT06DE.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(12).
           05  ADJT-CARGO-CLASS           PIC X(4).
           05  ADJT-REMARKS               PIC X(120).
           05  ADJT-CREATED-TS            PIC X(26).
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJT-EFFECTIVE-DATE        PIC 9(8).
           05  ADJT-EFFECTIVE-DATE-R REDEFINES ADJT-EFFECTIVE-DATE.
               10  ADJT-YYYY  PIC 9(4).
               10  ADJT-MM    PIC 99.
               10  ADJT-DD    PIC 99.
           05  ADJT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJT-CREATED-BY            PIC X(12).
           05  ADJT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJT-BROKER-REF            PIC X(14).
           05  ADJT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJT-LIEN-FLAG             PIC X.
           05  ADJT-FILLER          PIC X(18).
