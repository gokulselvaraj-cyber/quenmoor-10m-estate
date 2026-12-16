      * ==================================================================
      * COPYBOOK : EXPI03N9 - GULF INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI03N9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(16).
           05  EXPI-CARGO-CLASS           PIC X(4).
           05  EXPI-LINE-COUNT            PIC S9(9) COMP.
           05  EXPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPI-SURVEYOR-REF          PIC X(12).
           05  EXPI-REMARKS               PIC X(120).
           05  EXPI-FILLER          PIC X(37).
