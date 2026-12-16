      * ==================================================================
      * COPYBOOK : QUOM07S2 - GULF1MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM07S2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(16).
           05  QUOM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOM-INSURED-NAME          PIC X(60).
           05  QUOM-CARGO-CLASS           PIC X(4).
           05  QUOM-VOYAGE-REF            PIC X(16).
           05  QUOM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOM-VESSEL-NAME           PIC X(40).
           05  QUOM-LINE-COUNT            PIC S9(9) COMP.
           05  QUOM-REMARKS               PIC X(120).
           05  QUOM-FILLER          PIC X(18).
