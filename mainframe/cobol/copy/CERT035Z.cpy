      * ==================================================================
      * COPYBOOK : CERT035Z - IBERIA TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT035Z.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(16).
           05  CERT-APPROVED-FLAG         PIC X.
           05  CERT-STATUS-CODE           PIC X(3).
           05  CERT-VESSEL-NAME           PIC X(40).
           05  CERT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERT-PERIL-CODE            PIC X(4).
           05  CERT-VOYAGE-REF            PIC X(16).
           05  CERT-INSURED-NAME          PIC X(60).
           05  CERT-CREATED-BY            PIC X(12).
           05  CERT-PORT-OF-DISCHARGE     PIC X(5).
           05  CERT-UPDATED-TS            PIC X(26).
           05  CERT-FILLER          PIC X(39).
