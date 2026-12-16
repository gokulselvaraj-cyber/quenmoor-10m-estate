      * ==================================================================
      * COPYBOOK : VOYL02IC - NORDIC LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL02IC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(12).
           05  VOYL-STATUS-CODE           PIC X(3).
           05  VOYL-CREATED-BY            PIC X(12).
           05  VOYL-QUANTITY              PIC S9(9) COMP.
           05  VOYL-LIEN-FLAG             PIC X.
           05  VOYL-VESSEL-NAME           PIC X(40).
           05  VOYL-PORT-OF-LOADING       PIC X(5).
           05  VOYL-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYL-LINE-COUNT            PIC S9(9) COMP.
           05  VOYL-CONTACT-EMAIL         PIC X(80).
           05  VOYL-FILLER          PIC X(28).
