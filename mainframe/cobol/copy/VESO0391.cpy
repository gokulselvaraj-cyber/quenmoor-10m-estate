      * ==================================================================
      * COPYBOOK : VESO0391 - IBERIA OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO0391.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(16).
           05  VESO-PORT-OF-DISCHARGE     PIC X(5).
           05  VESO-BROKER-REF            PIC X(14).
           05  VESO-UPDATED-TS            PIC X(26).
           05  VESO-LINE-COUNT            PIC S9(9) COMP.
           05  VESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESO-VOYAGE-REF            PIC X(16).
           05  VESO-LIEN-FLAG             PIC X.
           05  VESO-CREATED-BY            PIC X(12).
           05  VESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESO-CONTACT-EMAIL         PIC X(80).
           05  VESO-FILLER          PIC X(29).
