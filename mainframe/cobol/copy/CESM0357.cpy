      * ==================================================================
      * COPYBOOK : CESM0357 - IBERIA MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM0357.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(16).
           05  CESM-CARGO-CLASS           PIC X(4).
           05  CESM-VOYAGE-REF            PIC X(16).
           05  CESM-SURVEYOR-REF          PIC X(12).
           05  CESM-PRIORITY              PIC S9(9) COMP.
           05  CESM-BROKER-REF            PIC X(14).
           05  CESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESM-CANCELLED-FLAG        PIC X.
           05  CESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESM-LIEN-FLAG             PIC X.
           05  CESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESM-PORT-OF-DISCHARGE     PIC X(5).
           05  CESM-LINE-COUNT            PIC S9(9) COMP.
           05  CESM-FILLER          PIC X(35).
