      * ==================================================================
      * COPYBOOK : VOYC028C - NORDIC CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC028C.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(16).
           05  VOYC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYC-STATUS-CODE           PIC X(3).
           05  VOYC-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYC-LIEN-FLAG             PIC X.
           05  VOYC-UPDATED-TS            PIC X(26).
           05  VOYC-CARGO-CLASS           PIC X(4).
           05  VOYC-FILLER          PIC X(28).
