      * ==================================================================
      * COPYBOOK : EXCT0803 - GULF1TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT0803.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-CREATED-TS            PIC X(26).
           05  EXCT-FILLER          PIC X(19).
