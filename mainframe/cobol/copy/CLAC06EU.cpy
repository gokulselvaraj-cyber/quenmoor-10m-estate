      * ==================================================================
      * COPYBOOK : CLAC06EU - AMER1CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC06EU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-CANCELLED-FLAG        PIC X.
           05  CLAC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-CARGO-CLASS           PIC X(4).
           05  CLAC-FILLER          PIC X(22).
