      * ==================================================================
      * COPYBOOK : INSC023F - AMER CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC023F.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-LIEN-FLAG             PIC X.
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-REMARKS               PIC X(120).
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-FILLER          PIC X(19).
