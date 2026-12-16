      * ==================================================================
      * COPYBOOK : SURH073G - NORDIC1HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH073G.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURH-TREATY-REF            PIC X(12).
           05  SURH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURH-APPROVED-FLAG         PIC X.
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-PORT-OF-LOADING       PIC X(5).
           05  SURH-CANCELLED-FLAG        PIC X.
           05  SURH-FILLER          PIC X(20).
