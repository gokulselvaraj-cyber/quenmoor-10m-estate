      * ==================================================================
      * COPYBOOK : CLAO04P6 - LEVANT OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO04P6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-PORT-OF-LOADING       PIC X(5).
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-BROKER-REF            PIC X(14).
           05  CLAO-LIEN-FLAG             PIC X.
           05  CLAO-SETTLEMENT-DATE       PIC 9(8).
           05  CLAO-SETTLEMENT-DATE-R REDEFINES CLAO-SETTLEMENT-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-APPROVED-FLAG         PIC X.
           05  CLAO-FILLER          PIC X(34).
