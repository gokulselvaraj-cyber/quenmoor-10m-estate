      * ==================================================================
      * COPYBOOK : CESB02WV - IBERIA BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB02WV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(16).
           05  CESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESB-QUANTITY              PIC S9(9) COMP.
           05  CESB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESB-PORT-OF-DISCHARGE     PIC X(5).
           05  CESB-EXPIRY-DATE           PIC 9(8).
           05  CESB-EXPIRY-DATE-R REDEFINES CESB-EXPIRY-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESB-LINE-COUNT            PIC S9(9) COMP.
           05  CESB-LIEN-FLAG             PIC X.
           05  CESB-FILLER          PIC X(23).
