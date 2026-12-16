      * ==================================================================
      * COPYBOOK : CLAM0726 - NORDIC1MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM0726.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-FILLER          PIC X(22).
