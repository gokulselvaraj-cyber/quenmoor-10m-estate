      * ==================================================================
      * COPYBOOK : PORF021Q - AMER FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF021Q.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(16).
           05  PORF-VESSEL-NAME           PIC X(40).
           05  PORF-BROKER-REF            PIC X(14).
           05  PORF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORF-INSURED-NAME          PIC X(60).
           05  PORF-CREATED-BY            PIC X(12).
           05  PORF-CREATED-TS            PIC X(26).
           05  PORF-COUNTRY-CODE          PIC X(2).
           05  PORF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORF-FILLER          PIC X(30).
