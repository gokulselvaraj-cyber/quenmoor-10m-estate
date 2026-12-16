      * ==================================================================
      * COPYBOOK : VOYP080O - GULF1PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP080O.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(12).
           05  VOYP-PRIORITY              PIC S9(9) COMP.
           05  VOYP-CANCELLED-FLAG        PIC X.
           05  VOYP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYP-PORT-OF-LOADING       PIC X(5).
           05  VOYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYP-LIEN-FLAG             PIC X.
           05  VOYP-APPROVED-FLAG         PIC X.
           05  VOYP-INSURED-NAME          PIC X(60).
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-SURVEYOR-REF          PIC X(12).
           05  VOYP-FILLER          PIC X(16).
