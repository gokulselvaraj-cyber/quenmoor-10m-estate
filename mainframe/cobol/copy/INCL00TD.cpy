      * ==================================================================
      * COPYBOOK : INCL00TD - EMEA LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL00TD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(10).
           05  INCL-LIEN-FLAG             PIC X.
           05  INCL-REMARKS               PIC X(120).
           05  INCL-LINE-COUNT            PIC S9(9) COMP.
           05  INCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCL-COUNTRY-CODE          PIC X(2).
           05  INCL-PORT-OF-DISCHARGE     PIC X(5).
           05  INCL-VOYAGE-REF            PIC X(16).
           05  INCL-QUANTITY              PIC S9(9) COMP.
           05  INCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCL-PORT-OF-LOADING       PIC X(5).
           05  INCL-TREATY-REF            PIC X(12).
           05  INCL-FILLER          PIC X(17).
