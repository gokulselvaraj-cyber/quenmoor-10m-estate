      * ==================================================================
      * COPYBOOK : PAYC07LG - IBERIA1CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC07LG.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYC-VOYAGE-REF            PIC X(16).
           05  PAYC-REMARKS               PIC X(120).
           05  PAYC-LIEN-FLAG             PIC X.
           05  PAYC-STATUS-CODE           PIC X(3).
           05  PAYC-PERIL-CODE            PIC X(4).
           05  PAYC-PORT-OF-LOADING       PIC X(5).
           05  PAYC-FILLER          PIC X(20).
