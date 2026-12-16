      * ==================================================================
      * COPYBOOK : LEDH028P - NORDIC HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH028P.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(16).
           05  LEDH-VOYAGE-REF            PIC X(16).
           05  LEDH-CARGO-CLASS           PIC X(4).
           05  LEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDH-BROKER-REF            PIC X(14).
           05  LEDH-PERIL-CODE            PIC X(4).
           05  LEDH-INSURED-NAME          PIC X(60).
           05  LEDH-COUNTRY-CODE          PIC X(2).
           05  LEDH-CREATED-BY            PIC X(12).
           05  LEDH-FILLER          PIC X(17).
