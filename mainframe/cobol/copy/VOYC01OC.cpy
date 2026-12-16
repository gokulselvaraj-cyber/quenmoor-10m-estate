      * ==================================================================
      * COPYBOOK : VOYC01OC - AMER CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC01OC.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(16).
           05  VOYC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYC-VOYAGE-REF            PIC X(16).
           05  VOYC-QUANTITY              PIC S9(9) COMP.
           05  VOYC-CANCELLED-FLAG        PIC X.
           05  VOYC-LIEN-FLAG             PIC X.
           05  VOYC-STATUS-CODE           PIC X(3).
           05  VOYC-COUNTRY-CODE          PIC X(2).
           05  VOYC-UPDATED-TS            PIC X(26).
           05  VOYC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYC-FILLER          PIC X(28).
