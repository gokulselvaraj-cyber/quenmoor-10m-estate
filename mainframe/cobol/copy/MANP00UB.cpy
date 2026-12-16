      * ==================================================================
      * COPYBOOK : MANP00UB - EMEA PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP00UB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(10).
           05  MANP-CANCELLED-FLAG        PIC X.
           05  MANP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANP-PORT-OF-DISCHARGE     PIC X(5).
           05  MANP-CARGO-CLASS           PIC X(4).
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-SURVEYOR-REF          PIC X(12).
           05  MANP-LINE-COUNT            PIC S9(9) COMP.
           05  MANP-TREATY-REF            PIC X(12).
           05  MANP-QUANTITY              PIC S9(9) COMP.
           05  MANP-FILLER          PIC X(27).
