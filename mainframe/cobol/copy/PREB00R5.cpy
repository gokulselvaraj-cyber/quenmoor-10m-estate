      * ==================================================================
      * COPYBOOK : PREB00R5 - EMEA BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB00R5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREB-TREATY-REF            PIC X(12).
           05  PREB-PORT-OF-LOADING       PIC X(5).
           05  PREB-LIEN-FLAG             PIC X.
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREB-FILLER          PIC X(33).
