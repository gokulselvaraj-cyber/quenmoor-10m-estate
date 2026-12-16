      * ==================================================================
      * COPYBOOK : SALC041L - BALTIC CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC041L.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(16).
           05  SALC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALC-BROKER-REF            PIC X(14).
           05  SALC-LIEN-FLAG             PIC X.
           05  SALC-QUANTITY              PIC S9(9) COMP.
           05  SALC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALC-UPDATED-TS            PIC X(26).
           05  SALC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALC-CREATED-TS            PIC X(26).
           05  SALC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALC-CONTACT-EMAIL         PIC X(80).
           05  SALC-FILLER          PIC X(25).
