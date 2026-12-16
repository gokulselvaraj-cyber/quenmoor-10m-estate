      * ==================================================================
      * COPYBOOK : STAO07WX - GULF1OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO07WX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(10).
           05  STAO-VOYAGE-REF            PIC X(16).
           05  STAO-INSURED-NAME          PIC X(60).
           05  STAO-PERIL-CODE            PIC X(4).
           05  STAO-CANCELLED-FLAG        PIC X.
           05  STAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAO-UPDATED-TS            PIC X(26).
           05  STAO-REMARKS               PIC X(120).
           05  STAO-LIEN-FLAG             PIC X.
           05  STAO-PRIORITY              PIC S9(9) COMP.
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAO-CONTACT-EMAIL         PIC X(80).
           05  STAO-FILLER          PIC X(25).
