      * ==================================================================
      * COPYBOOK : INVH02OR - NORDIC HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH02OR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(12).
           05  INVH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVH-REMARKS               PIC X(120).
           05  INVH-CANCELLED-FLAG        PIC X.
           05  INVH-VESSEL-NAME           PIC X(40).
           05  INVH-CARGO-CLASS           PIC X(4).
           05  INVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-TREATY-REF            PIC X(12).
           05  INVH-FILLER          PIC X(19).
