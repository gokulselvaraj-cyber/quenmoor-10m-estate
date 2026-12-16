      * ==================================================================
      * COPYBOOK : BINL03GS - GULF LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL03GS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(12).
           05  BINL-QUANTITY              PIC S9(9) COMP.
           05  BINL-BROKER-REF            PIC X(14).
           05  BINL-COUNTRY-CODE          PIC X(2).
           05  BINL-SURVEYOR-REF          PIC X(12).
           05  BINL-STATUS-CODE           PIC X(3).
           05  BINL-CARGO-CLASS           PIC X(4).
           05  BINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINL-VESSEL-NAME           PIC X(40).
           05  BINL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINL-LINE-COUNT            PIC S9(9) COMP.
           05  BINL-FILLER          PIC X(20).
