      * ==================================================================
      * COPYBOOK : DEPI01EX - APAC INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI01EX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-PORT-OF-LOADING       PIC X(5).
           05  DEPI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPI-CARGO-CLASS           PIC X(4).
           05  DEPI-VOYAGE-REF            PIC X(16).
           05  DEPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPI-REMARKS               PIC X(120).
           05  DEPI-STATUS-CODE           PIC X(3).
           05  DEPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPI-FILLER          PIC X(25).
