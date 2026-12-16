      * ==================================================================
      * COPYBOOK : PORB00C2 - BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB00C2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(16).
           05  PORB-LIEN-FLAG             PIC X.
           05  PORB-CARGO-CLASS           PIC X(4).
           05  PORB-CURRENCY-CODE         PIC X(3).
           05  PORB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORB-TREATY-REF            PIC X(12).
           05  PORB-SURVEYOR-REF          PIC X(12).
           05  PORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-CREATED-TS            PIC X(26).
           05  PORB-PORT-OF-DISCHARGE     PIC X(5).
           05  PORB-QUANTITY              PIC S9(9) COMP.
           05  PORB-FILLER          PIC X(18).
