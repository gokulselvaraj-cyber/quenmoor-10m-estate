      * ==================================================================
      * COPYBOOK : CONH07DY - IBERIA1HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH07DY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(16).
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-PERIL-CODE            PIC X(4).
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-INSURED-NAME          PIC X(60).
           05  CONH-SETTLEMENT-DATE       PIC 9(8).
           05  CONH-SETTLEMENT-DATE-R REDEFINES CONH-SETTLEMENT-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-FILLER          PIC X(38).
