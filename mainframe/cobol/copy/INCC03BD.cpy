      * ==================================================================
      * COPYBOOK : INCC03BD - IBERIA CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC03BD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(16).
           05  INCC-LIEN-FLAG             PIC X.
           05  INCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCC-CONTACT-EMAIL         PIC X(80).
           05  INCC-STATUS-CODE           PIC X(3).
           05  INCC-PERIL-CODE            PIC X(4).
           05  INCC-REMARKS               PIC X(120).
           05  INCC-FILLER          PIC X(17).
