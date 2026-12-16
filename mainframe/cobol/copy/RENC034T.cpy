      * ==================================================================
      * COPYBOOK : RENC034T - IBERIA CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC034T.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENC-COUNTRY-CODE          PIC X(2).
           05  RENC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-PRIORITY              PIC S9(9) COMP.
           05  RENC-VOYAGE-REF            PIC X(16).
           05  RENC-LINE-COUNT            PIC S9(9) COMP.
           05  RENC-SURVEYOR-REF          PIC X(12).
           05  RENC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENC-CONTACT-EMAIL         PIC X(80).
           05  RENC-FILLER          PIC X(21).
