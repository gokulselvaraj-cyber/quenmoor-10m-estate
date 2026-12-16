      * ==================================================================
      * COPYBOOK : CERT00XZ - EMEA TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT00XZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(12).
           05  CERT-STATUS-CODE           PIC X(3).
           05  CERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-PORT-OF-DISCHARGE     PIC X(5).
           05  CERT-TREATY-REF            PIC X(12).
           05  CERT-CARGO-CLASS           PIC X(4).
           05  CERT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERT-LIEN-FLAG             PIC X.
           05  CERT-QUANTITY              PIC S9(9) COMP.
           05  CERT-SETTLEMENT-DATE       PIC 9(8).
           05  CERT-SETTLEMENT-DATE-R REDEFINES CERT-SETTLEMENT-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-CURRENCY-CODE         PIC X(3).
           05  CERT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERT-CREATED-BY            PIC X(12).
           05  CERT-FILLER          PIC X(39).
