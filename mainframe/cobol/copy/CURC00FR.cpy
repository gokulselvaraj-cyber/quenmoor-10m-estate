      * ==================================================================
      * COPYBOOK : CURC00FR - CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC00FR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(12).
           05  CURC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURC-PERIL-CODE            PIC X(4).
           05  CURC-LIEN-FLAG             PIC X.
           05  CURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURC-CONTACT-EMAIL         PIC X(80).
           05  CURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-CANCELLED-FLAG        PIC X.
           05  CURC-BROKER-REF            PIC X(14).
           05  CURC-PORT-OF-DISCHARGE     PIC X(5).
           05  CURC-FILLER          PIC X(31).
