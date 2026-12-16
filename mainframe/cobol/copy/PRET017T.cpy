      * ==================================================================
      * COPYBOOK : PRET017T - APAC TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET017T.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(10).
           05  PRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRET-PERIL-CODE            PIC X(4).
           05  PRET-BROKER-REF            PIC X(14).
           05  PRET-CREATED-BY            PIC X(12).
           05  PRET-CARGO-CLASS           PIC X(4).
           05  PRET-LIEN-FLAG             PIC X.
           05  PRET-QUANTITY              PIC S9(9) COMP.
           05  PRET-FILLER          PIC X(33).
