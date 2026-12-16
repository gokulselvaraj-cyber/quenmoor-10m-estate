      * ==================================================================
      * COPYBOOK : RENC048T - BALTIC CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC048T.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-BROKER-REF            PIC X(14).
           05  RENC-QUANTITY              PIC S9(9) COMP.
           05  RENC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-STATUS-CODE           PIC X(3).
           05  RENC-PRIORITY              PIC S9(9) COMP.
           05  RENC-INSURED-NAME          PIC X(60).
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-LIEN-FLAG             PIC X.
           05  RENC-FILLER          PIC X(21).
