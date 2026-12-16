      * ==================================================================
      * COPYBOOK : RECC06B8 - AMER1CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC06B8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECC-PORT-OF-DISCHARGE     PIC X(5).
           05  RECC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-CREATED-TS            PIC X(26).
           05  RECC-SURVEYOR-REF          PIC X(12).
           05  RECC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-SETTLEMENT-DATE       PIC 9(8).
           05  RECC-SETTLEMENT-DATE-R REDEFINES RECC-SETTLEMENT-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-FILLER          PIC X(36).
