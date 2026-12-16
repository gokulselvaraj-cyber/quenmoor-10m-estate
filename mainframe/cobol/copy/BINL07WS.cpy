      * ==================================================================
      * COPYBOOK : BINL07WS - GULF1LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL07WS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(12).
           05  BINL-LIEN-FLAG             PIC X.
           05  BINL-STATUS-CODE           PIC X(3).
           05  BINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINL-BROKER-REF            PIC X(14).
           05  BINL-INSURED-NAME          PIC X(60).
           05  BINL-APPROVED-FLAG         PIC X.
           05  BINL-PERIL-CODE            PIC X(4).
           05  BINL-TREATY-REF            PIC X(12).
           05  BINL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINL-FILLER          PIC X(20).
