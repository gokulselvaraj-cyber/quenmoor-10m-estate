      * ==================================================================
      * COPYBOOK : INCL01XD - AMER LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL01XD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(12).
           05  INCL-BROKER-REF            PIC X(14).
           05  INCL-QUANTITY              PIC S9(9) COMP.
           05  INCL-APPROVED-FLAG         PIC X.
           05  INCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCL-LIEN-FLAG             PIC X.
           05  INCL-CANCELLED-FLAG        PIC X.
           05  INCL-FILLER          PIC X(17).
