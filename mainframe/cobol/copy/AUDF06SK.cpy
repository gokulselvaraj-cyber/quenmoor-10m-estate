      * ==================================================================
      * COPYBOOK : AUDF06SK - NORDIC1FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF06SK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-INSURED-NAME          PIC X(60).
           05  AUDF-REMARKS               PIC X(120).
           05  AUDF-LIEN-FLAG             PIC X.
           05  AUDF-CARGO-CLASS           PIC X(4).
           05  AUDF-CREATED-BY            PIC X(12).
           05  AUDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDF-PORT-OF-LOADING       PIC X(5).
           05  AUDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-LINE-COUNT            PIC S9(9) COMP.
           05  AUDF-PRIORITY              PIC S9(9) COMP.
           05  AUDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDF-FILLER          PIC X(36).
