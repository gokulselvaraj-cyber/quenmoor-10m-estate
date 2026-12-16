      * ==================================================================
      * COPYBOOK : INSC03RF - GULF CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC03RF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-PORT-OF-LOADING       PIC X(5).
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-REMARKS               PIC X(120).
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-LINE-COUNT            PIC S9(9) COMP.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-FILLER          PIC X(19).
