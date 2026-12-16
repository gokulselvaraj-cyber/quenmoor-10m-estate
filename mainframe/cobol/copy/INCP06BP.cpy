      * ==================================================================
      * COPYBOOK : INCP06BP - AMER1PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP06BP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(10).
           05  INCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCP-CREATED-BY            PIC X(12).
           05  INCP-PORT-OF-LOADING       PIC X(5).
           05  INCP-VOYAGE-REF            PIC X(16).
           05  INCP-LIEN-FLAG             PIC X.
           05  INCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCP-FILLER          PIC X(29).
