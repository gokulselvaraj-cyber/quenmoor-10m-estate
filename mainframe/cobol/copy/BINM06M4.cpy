      * ==================================================================
      * COPYBOOK : BINM06M4 - AMER1MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM06M4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(16).
           05  BINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINM-EXPIRY-DATE           PIC 9(8).
           05  BINM-EXPIRY-DATE-R REDEFINES BINM-EXPIRY-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINM-PORT-OF-DISCHARGE     PIC X(5).
           05  BINM-STATUS-CODE           PIC X(3).
           05  BINM-LIEN-FLAG             PIC X.
           05  BINM-PORT-OF-LOADING       PIC X(5).
           05  BINM-SETTLEMENT-DATE       PIC 9(8).
           05  BINM-SETTLEMENT-DATE-R REDEFINES BINM-SETTLEMENT-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-FILLER          PIC X(20).
