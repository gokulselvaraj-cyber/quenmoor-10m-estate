      * ==================================================================
      * COPYBOOK : CERT01HZ - APAC TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT01HZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(12).
           05  CERT-APPROVED-FLAG         PIC X.
           05  CERT-STATUS-CODE           PIC X(3).
           05  CERT-QUANTITY              PIC S9(9) COMP.
           05  CERT-CREATED-TS            PIC X(26).
           05  CERT-INSURED-NAME          PIC X(60).
           05  CERT-LIEN-FLAG             PIC X.
           05  CERT-CARGO-CLASS           PIC X(4).
           05  CERT-REMARKS               PIC X(120).
           05  CERT-PRIORITY              PIC S9(9) COMP.
           05  CERT-FILLER          PIC X(39).
