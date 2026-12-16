      * ==================================================================
      * COPYBOOK : PORL03J2 - GULF LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL03J2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(12).
           05  PORL-CANCELLED-FLAG        PIC X.
           05  PORL-LINE-COUNT            PIC S9(9) COMP.
           05  PORL-COUNTRY-CODE          PIC X(2).
           05  PORL-LIEN-FLAG             PIC X.
           05  PORL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORL-FILLER          PIC X(30).
