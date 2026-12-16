      * ==================================================================
      * COPYBOOK : INCL03LD - GULF LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL03LD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(10).
           05  INCL-UPDATED-TS            PIC X(26).
           05  INCL-LIEN-FLAG             PIC X.
           05  INCL-CREATED-BY            PIC X(12).
           05  INCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCL-CANCELLED-FLAG        PIC X.
           05  INCL-CREATED-TS            PIC X(26).
           05  INCL-LINE-COUNT            PIC S9(9) COMP.
           05  INCL-STATUS-CODE           PIC X(3).
           05  INCL-FILLER          PIC X(17).
