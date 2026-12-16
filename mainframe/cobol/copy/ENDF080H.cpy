      * ==================================================================
      * COPYBOOK : ENDF080H - GULF1FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF080H.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(12).
           05  ENDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDF-LIEN-FLAG             PIC X.
           05  ENDF-CURRENCY-CODE         PIC X(3).
           05  ENDF-SURVEYOR-REF          PIC X(12).
           05  ENDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDF-BROKER-REF            PIC X(14).
           05  ENDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDF-INSURED-NAME          PIC X(60).
           05  ENDF-FILLER          PIC X(33).
