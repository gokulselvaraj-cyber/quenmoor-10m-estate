      * ==================================================================
      * COPYBOOK : SALL00ZL - EMEA LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL00ZL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(12).
           05  SALL-LINE-COUNT            PIC S9(9) COMP.
           05  SALL-PERIL-CODE            PIC X(4).
           05  SALL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALL-QUANTITY              PIC S9(9) COMP.
           05  SALL-SURVEYOR-REF          PIC X(12).
           05  SALL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALL-LIEN-FLAG             PIC X.
           05  SALL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALL-INSURED-NAME          PIC X(60).
           05  SALL-FILLER          PIC X(25).
