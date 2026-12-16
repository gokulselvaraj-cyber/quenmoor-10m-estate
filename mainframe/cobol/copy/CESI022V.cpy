      * ==================================================================
      * COPYBOOK : CESI022V - AMER INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI022V.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(16).
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESI-SURVEYOR-REF          PIC X(12).
           05  CESI-REMARKS               PIC X(120).
           05  CESI-CANCELLED-FLAG        PIC X.
           05  CESI-LINE-COUNT            PIC S9(9) COMP.
           05  CESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESI-CARGO-CLASS           PIC X(4).
           05  CESI-STATUS-CODE           PIC X(3).
           05  CESI-FILLER          PIC X(23).
