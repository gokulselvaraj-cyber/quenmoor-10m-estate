      * ==================================================================
      * COPYBOOK : INCC013D - EMEA CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC013D.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(12).
           05  INCC-CREATED-TS            PIC X(26).
           05  INCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-INSURED-NAME          PIC X(60).
           05  INCC-STATUS-CODE           PIC X(3).
           05  INCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCC-QUANTITY              PIC S9(9) COMP.
           05  INCC-SURVEYOR-REF          PIC X(12).
           05  INCC-APPROVED-FLAG         PIC X.
           05  INCC-LINE-COUNT            PIC S9(9) COMP.
           05  INCC-CREATED-BY            PIC X(12).
           05  INCC-PERIL-CODE            PIC X(4).
           05  INCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCC-FILLER          PIC X(17).
