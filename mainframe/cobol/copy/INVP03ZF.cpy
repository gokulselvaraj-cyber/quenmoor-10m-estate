      * ==================================================================
      * COPYBOOK : INVP03ZF - BALTIC PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP03ZF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(16).
           05  INVP-CARGO-CLASS           PIC X(4).
           05  INVP-VESSEL-NAME           PIC X(40).
           05  INVP-SETTLEMENT-DATE       PIC 9(8).
           05  INVP-SETTLEMENT-DATE-R REDEFINES INVP-SETTLEMENT-DATE.
               10  INVP-YYYY  PIC 9(4).
               10  INVP-MM    PIC 99.
               10  INVP-DD    PIC 99.
           05  INVP-VOYAGE-REF            PIC X(16).
           05  INVP-CREATED-BY            PIC X(12).
           05  INVP-APPROVED-FLAG         PIC X.
           05  INVP-LIEN-FLAG             PIC X.
           05  INVP-PORT-OF-LOADING       PIC X(5).
           05  INVP-COUNTRY-CODE          PIC X(2).
           05  INVP-CANCELLED-FLAG        PIC X.
           05  INVP-FILLER          PIC X(19).
