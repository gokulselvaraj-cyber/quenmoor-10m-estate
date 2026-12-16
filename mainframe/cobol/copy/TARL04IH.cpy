      * ==================================================================
      * COPYBOOK : TARL04IH - LEVANT LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL04IH.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(12).
           05  TARL-SURVEYOR-REF          PIC X(12).
           05  TARL-STATUS-CODE           PIC X(3).
           05  TARL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARL-CARGO-CLASS           PIC X(4).
           05  TARL-APPROVED-FLAG         PIC X.
           05  TARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARL-SETTLEMENT-DATE       PIC 9(8).
           05  TARL-SETTLEMENT-DATE-R REDEFINES TARL-SETTLEMENT-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-PORT-OF-LOADING       PIC X(5).
           05  TARL-CREATED-TS            PIC X(26).
           05  TARL-LIEN-FLAG             PIC X.
           05  TARL-CONTACT-EMAIL         PIC X(80).
           05  TARL-FILLER          PIC X(33).
