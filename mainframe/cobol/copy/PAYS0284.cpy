      * ==================================================================
      * COPYBOOK : PAYS0284 - NORDIC STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS0284.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(10).
           05  PAYS-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYS-PORT-OF-LOADING       PIC X(5).
           05  PAYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-QUANTITY              PIC S9(9) COMP.
           05  PAYS-BROKER-REF            PIC X(14).
           05  PAYS-STATUS-CODE           PIC X(3).
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-TREATY-REF            PIC X(12).
           05  PAYS-FILLER          PIC X(20).
