      * ==================================================================
      * COPYBOOK : INCC08BD - GULF1CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC08BD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(12).
           05  INCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-PORT-OF-LOADING       PIC X(5).
           05  INCC-CARGO-CLASS           PIC X(4).
           05  INCC-VOYAGE-REF            PIC X(16).
           05  INCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCC-INSURED-NAME          PIC X(60).
           05  INCC-LIEN-FLAG             PIC X.
           05  INCC-FILLER          PIC X(17).
