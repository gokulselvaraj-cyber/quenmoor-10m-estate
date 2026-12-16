      * ==================================================================
      * COPYBOOK : ENDH06HH - AMER1HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH06HH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(12).
           05  ENDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDH-CARGO-CLASS           PIC X(4).
           05  ENDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-VESSEL-NAME           PIC X(40).
           05  ENDH-CONTACT-EMAIL         PIC X(80).
           05  ENDH-QUANTITY              PIC S9(9) COMP.
           05  ENDH-VOYAGE-REF            PIC X(16).
           05  ENDH-CURRENCY-CODE         PIC X(3).
           05  ENDH-LIEN-FLAG             PIC X.
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-PORT-OF-LOADING       PIC X(5).
           05  ENDH-FILLER          PIC X(21).
