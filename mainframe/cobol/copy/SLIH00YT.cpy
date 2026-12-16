      * ==================================================================
      * COPYBOOK : SLIH00YT - EMEA HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH00YT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(16).
           05  SLIH-BROKER-REF            PIC X(14).
           05  SLIH-INSURED-NAME          PIC X(60).
           05  SLIH-PERIL-CODE            PIC X(4).
           05  SLIH-PORT-OF-LOADING       PIC X(5).
           05  SLIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIH-LIEN-FLAG             PIC X.
           05  SLIH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-TREATY-REF            PIC X(12).
           05  SLIH-FILLER          PIC X(21).
