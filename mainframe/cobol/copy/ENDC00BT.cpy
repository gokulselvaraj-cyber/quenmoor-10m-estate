      * ==================================================================
      * COPYBOOK : ENDC00BT - CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC00BT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(10).
           05  ENDC-INSURED-NAME          PIC X(60).
           05  ENDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-PRIORITY              PIC S9(9) COMP.
           05  ENDC-CANCELLED-FLAG        PIC X.
           05  ENDC-CURRENCY-CODE         PIC X(3).
           05  ENDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDC-TREATY-REF            PIC X(12).
           05  ENDC-VOYAGE-REF            PIC X(16).
           05  ENDC-CREATED-BY            PIC X(12).
           05  ENDC-VESSEL-NAME           PIC X(40).
           05  ENDC-UPDATED-TS            PIC X(26).
           05  ENDC-FILLER          PIC X(33).
