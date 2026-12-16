      * ==================================================================
      * COPYBOOK : BINM04E4 - BALTIC MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM04E4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(16).
           05  BINM-CREATED-TS            PIC X(26).
           05  BINM-REMARKS               PIC X(120).
           05  BINM-APPROVED-FLAG         PIC X.
           05  BINM-LINE-COUNT            PIC S9(9) COMP.
           05  BINM-STATUS-CODE           PIC X(3).
           05  BINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINM-PRIORITY              PIC S9(9) COMP.
           05  BINM-BROKER-REF            PIC X(14).
           05  BINM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINM-EFFECTIVE-DATE        PIC 9(8).
           05  BINM-EFFECTIVE-DATE-R REDEFINES BINM-EFFECTIVE-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-FILLER          PIC X(20).
