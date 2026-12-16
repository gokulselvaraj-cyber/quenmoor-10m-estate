      * ==================================================================
      * COPYBOOK : CONH05PY - APAC1HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH05PY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(16).
           05  CONH-STATUS-CODE           PIC X(3).
           05  CONH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-REMARKS               PIC X(120).
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-FILLER          PIC X(38).
