      * ==================================================================
      * COPYBOOK : DEDC02GJ - NORDIC CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC02GJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(16).
           05  DEDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDC-LIEN-FLAG             PIC X.
           05  DEDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDC-CREATED-BY            PIC X(12).
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-LINE-COUNT            PIC S9(9) COMP.
           05  DEDC-STATUS-CODE           PIC X(3).
           05  DEDC-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDC-FILLER          PIC X(35).
