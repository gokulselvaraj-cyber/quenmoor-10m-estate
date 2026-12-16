      * ==================================================================
      * COPYBOOK : CONO07UM - GULF1OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO07UM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(10).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-CANCELLED-FLAG        PIC X.
           05  CONO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONO-PORT-OF-DISCHARGE     PIC X(5).
           05  CONO-CREATED-BY            PIC X(12).
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-REMARKS               PIC X(120).
           05  CONO-LINE-COUNT            PIC S9(9) COMP.
           05  CONO-FILLER          PIC X(38).
