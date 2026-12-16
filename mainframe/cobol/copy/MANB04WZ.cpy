      * ==================================================================
      * COPYBOOK : MANB04WZ - LEVANT BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB04WZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(10).
           05  MANB-CARGO-CLASS           PIC X(4).
           05  MANB-CURRENCY-CODE         PIC X(3).
           05  MANB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANB-STATUS-CODE           PIC X(3).
           05  MANB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANB-APPROVED-FLAG         PIC X.
           05  MANB-CREATED-BY            PIC X(12).
           05  MANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANB-SURVEYOR-REF          PIC X(12).
           05  MANB-FILLER          PIC X(27).
