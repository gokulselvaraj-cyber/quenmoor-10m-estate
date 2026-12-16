      * ==================================================================
      * COPYBOOK : VESI02VP - IBERIA INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI02VP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(16).
           05  VESI-QUANTITY              PIC S9(9) COMP.
           05  VESI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESI-VOYAGE-REF            PIC X(16).
           05  VESI-LIEN-FLAG             PIC X.
           05  VESI-APPROVED-FLAG         PIC X.
           05  VESI-PORT-OF-LOADING       PIC X(5).
           05  VESI-PERIL-CODE            PIC X(4).
           05  VESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESI-INSURED-NAME          PIC X(60).
           05  VESI-CURRENCY-CODE         PIC X(3).
           05  VESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESI-FILLER          PIC X(29).
