      * ==================================================================
      * COPYBOOK : DEPM0459 - BALTIC MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM0459.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(16).
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-COUNTRY-CODE          PIC X(2).
           05  DEPM-INSURED-NAME          PIC X(60).
           05  DEPM-VOYAGE-REF            PIC X(16).
           05  DEPM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-STATUS-CODE           PIC X(3).
           05  DEPM-LIEN-FLAG             PIC X.
           05  DEPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPM-LINE-COUNT            PIC S9(9) COMP.
           05  DEPM-FILLER          PIC X(37).
