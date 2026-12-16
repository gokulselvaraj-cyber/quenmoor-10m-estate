      * ==================================================================
      * COPYBOOK : EXCC04WF - LEVANT CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC04WF.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-SURVEYOR-REF          PIC X(12).
           05  EXCC-CARGO-CLASS           PIC X(4).
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-BROKER-REF            PIC X(14).
           05  EXCC-REMARKS               PIC X(120).
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-CREATED-BY            PIC X(12).
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-TREATY-REF            PIC X(12).
           05  EXCC-FILLER          PIC X(31).
