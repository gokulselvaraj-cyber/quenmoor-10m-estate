      * ==================================================================
      * COPYBOOK : PAYS0144 - APAC STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS0144.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(16).
           05  PAYS-CONTACT-EMAIL         PIC X(80).
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYS-PERIL-CODE            PIC X(4).
           05  PAYS-CREATED-BY            PIC X(12).
           05  PAYS-SURVEYOR-REF          PIC X(12).
           05  PAYS-VOYAGE-REF            PIC X(16).
           05  PAYS-PRIORITY              PIC S9(9) COMP.
           05  PAYS-CURRENCY-CODE         PIC X(3).
           05  PAYS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYS-FILLER          PIC X(20).
