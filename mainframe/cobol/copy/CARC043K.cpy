      * ==================================================================
      * COPYBOOK : CARC043K - BALTIC CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC043K.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(10).
           05  CARC-VOYAGE-REF            PIC X(16).
           05  CARC-VESSEL-NAME           PIC X(40).
           05  CARC-LIEN-FLAG             PIC X.
           05  CARC-CREATED-TS            PIC X(26).
           05  CARC-UPDATED-TS            PIC X(26).
           05  CARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-BROKER-REF            PIC X(14).
           05  CARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARC-PORT-OF-LOADING       PIC X(5).
           05  CARC-QUANTITY              PIC S9(9) COMP.
           05  CARC-FILLER          PIC X(24).
