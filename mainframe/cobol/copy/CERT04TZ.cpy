      * ==================================================================
      * COPYBOOK : CERT04TZ - LEVANT TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT04TZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(12).
           05  CERT-VOYAGE-REF            PIC X(16).
           05  CERT-SETTLEMENT-DATE       PIC 9(8).
           05  CERT-SETTLEMENT-DATE-R REDEFINES CERT-SETTLEMENT-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-INSURED-NAME          PIC X(60).
           05  CERT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-EXPIRY-DATE           PIC 9(8).
           05  CERT-EXPIRY-DATE-R REDEFINES CERT-EXPIRY-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-STATUS-CODE           PIC X(3).
           05  CERT-FILLER          PIC X(39).
