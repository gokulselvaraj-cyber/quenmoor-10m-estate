      * ==================================================================
      * COPYBOOK : CARR02SW - IBERIA REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR02SW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(16).
           05  CARR-STATUS-CODE           PIC X(3).
           05  CARR-BROKER-REF            PIC X(14).
           05  CARR-CARGO-CLASS           PIC X(4).
           05  CARR-VOYAGE-REF            PIC X(16).
           05  CARR-LIEN-FLAG             PIC X.
           05  CARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-LINE-COUNT            PIC S9(9) COMP.
           05  CARR-FILLER          PIC X(24).
