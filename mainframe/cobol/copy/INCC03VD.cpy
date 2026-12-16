      * ==================================================================
      * COPYBOOK : INCC03VD - GULF CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC03VD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(12).
           05  INCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-REMARKS               PIC X(120).
           05  INCC-TREATY-REF            PIC X(12).
           05  INCC-PRIORITY              PIC S9(9) COMP.
           05  INCC-CONTACT-EMAIL         PIC X(80).
           05  INCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCC-LIEN-FLAG             PIC X.
           05  INCC-COUNTRY-CODE          PIC X(2).
           05  INCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCC-FILLER          PIC X(17).
