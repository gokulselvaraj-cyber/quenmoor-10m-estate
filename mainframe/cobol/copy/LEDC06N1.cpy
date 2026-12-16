      * ==================================================================
      * COPYBOOK : LEDC06N1 - AMER1CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC06N1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(16).
           05  LEDC-LINE-COUNT            PIC S9(9) COMP.
           05  LEDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDC-LIEN-FLAG             PIC X.
           05  LEDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDC-CREATED-TS            PIC X(26).
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-UPDATED-TS            PIC X(26).
           05  LEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDC-VESSEL-NAME           PIC X(40).
           05  LEDC-REMARKS               PIC X(120).
           05  LEDC-CREATED-BY            PIC X(12).
           05  LEDC-FILLER          PIC X(29).
