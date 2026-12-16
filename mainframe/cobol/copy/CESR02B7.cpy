      * ==================================================================
      * COPYBOOK : CESR02B7 - NORDIC REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR02B7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(10).
           05  CESR-CURRENCY-CODE         PIC X(3).
           05  CESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESR-VESSEL-NAME           PIC X(40).
           05  CESR-CARGO-CLASS           PIC X(4).
           05  CESR-INSURED-NAME          PIC X(60).
           05  CESR-TREATY-REF            PIC X(12).
           05  CESR-CREATED-TS            PIC X(26).
           05  CESR-SURVEYOR-REF          PIC X(12).
           05  CESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESR-PORT-OF-LOADING       PIC X(5).
           05  CESR-LIEN-FLAG             PIC X.
           05  CESR-FILLER          PIC X(35).
