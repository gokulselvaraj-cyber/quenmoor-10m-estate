      * ==================================================================
      * COPYBOOK : PAYS01O4 - AMER STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS01O4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(16).
           05  PAYS-LINE-COUNT            PIC S9(9) COMP.
           05  PAYS-CURRENCY-CODE         PIC X(3).
           05  PAYS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-PORT-OF-LOADING       PIC X(5).
           05  PAYS-CREATED-BY            PIC X(12).
           05  PAYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYS-REMARKS               PIC X(120).
           05  PAYS-STATUS-CODE           PIC X(3).
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-FILLER          PIC X(20).
