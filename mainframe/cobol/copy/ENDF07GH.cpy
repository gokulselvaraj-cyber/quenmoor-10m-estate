      * ==================================================================
      * COPYBOOK : ENDF07GH - IBERIA1FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF07GH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(12).
           05  ENDF-REMARKS               PIC X(120).
           05  ENDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDF-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDF-PORT-OF-LOADING       PIC X(5).
           05  ENDF-TREATY-REF            PIC X(12).
           05  ENDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDF-LINE-COUNT            PIC S9(9) COMP.
           05  ENDF-COUNTRY-CODE          PIC X(2).
           05  ENDF-FILLER          PIC X(33).
