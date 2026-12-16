      * ==================================================================
      * COPYBOOK : POLI0690 - AMER1INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI0690.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-TREATY-REF            PIC X(12).
           05  POLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLI-CREATED-BY            PIC X(12).
           05  POLI-CARGO-CLASS           PIC X(4).
           05  POLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLI-STATUS-CODE           PIC X(3).
           05  POLI-BROKER-REF            PIC X(14).
           05  POLI-FILLER          PIC X(28).
