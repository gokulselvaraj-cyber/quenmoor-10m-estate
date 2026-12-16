      * ==================================================================
      * COPYBOOK : SLIM038H - IBERIA MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM038H.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(10).
           05  SLIM-PERIL-CODE            PIC X(4).
           05  SLIM-CREATED-BY            PIC X(12).
           05  SLIM-LINE-COUNT            PIC S9(9) COMP.
           05  SLIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIM-LIEN-FLAG             PIC X.
           05  SLIM-PORT-OF-LOADING       PIC X(5).
           05  SLIM-SURVEYOR-REF          PIC X(12).
           05  SLIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIM-CURRENCY-CODE         PIC X(3).
           05  SLIM-INSURED-NAME          PIC X(60).
           05  SLIM-APPROVED-FLAG         PIC X.
           05  SLIM-FILLER          PIC X(33).
