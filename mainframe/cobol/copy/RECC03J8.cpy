      * ==================================================================
      * COPYBOOK : RECC03J8 - GULF CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC03J8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-PRIORITY              PIC S9(9) COMP.
           05  RECC-SURVEYOR-REF          PIC X(12).
           05  RECC-LINE-COUNT            PIC S9(9) COMP.
           05  RECC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECC-REMARKS               PIC X(120).
           05  RECC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECC-FILLER          PIC X(36).
