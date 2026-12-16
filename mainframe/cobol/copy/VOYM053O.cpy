      * ==================================================================
      * COPYBOOK : VOYM053O - EMEA1MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM053O.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(10).
           05  VOYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYM-LIEN-FLAG             PIC X.
           05  VOYM-PORT-OF-LOADING       PIC X(5).
           05  VOYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-STATUS-CODE           PIC X(3).
           05  VOYM-QUANTITY              PIC S9(9) COMP.
           05  VOYM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYM-UPDATED-TS            PIC X(26).
           05  VOYM-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYM-REMARKS               PIC X(120).
           05  VOYM-CONTACT-EMAIL         PIC X(80).
           05  VOYM-CANCELLED-FLAG        PIC X.
           05  VOYM-FILLER          PIC X(28).
