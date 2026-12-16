      * ==================================================================
      * COPYBOOK : CERT07LZ - IBERIA1TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT07LZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(12).
           05  CERT-PORT-OF-LOADING       PIC X(5).
           05  CERT-INSURED-NAME          PIC X(60).
           05  CERT-VOYAGE-REF            PIC X(16).
           05  CERT-PORT-OF-DISCHARGE     PIC X(5).
           05  CERT-BROKER-REF            PIC X(14).
           05  CERT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERT-COUNTRY-CODE          PIC X(2).
           05  CERT-TREATY-REF            PIC X(12).
           05  CERT-FILLER          PIC X(39).
