      * ==================================================================
      * COPYBOOK : INSS05M3 - APAC1STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS05M3.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-SURVEYOR-REF          PIC X(12).
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-PORT-OF-DISCHARGE     PIC X(5).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-FILLER          PIC X(19).
