      * ==================================================================
      * COPYBOOK : SALC02XL - IBERIA CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC02XL.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(16).
           05  SALC-REMARKS               PIC X(120).
           05  SALC-CREATED-BY            PIC X(12).
           05  SALC-PORT-OF-LOADING       PIC X(5).
           05  SALC-VOYAGE-REF            PIC X(16).
           05  SALC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALC-SURVEYOR-REF          PIC X(12).
           05  SALC-LIEN-FLAG             PIC X.
           05  SALC-PRIORITY              PIC S9(9) COMP.
           05  SALC-FILLER          PIC X(25).
