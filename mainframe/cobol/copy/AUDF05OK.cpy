      * ==================================================================
      * COPYBOOK : AUDF05OK - APAC1FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF05OK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-COUNTRY-CODE          PIC X(2).
           05  AUDF-INSURED-NAME          PIC X(60).
           05  AUDF-LIEN-FLAG             PIC X.
           05  AUDF-BROKER-REF            PIC X(14).
           05  AUDF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDF-CARGO-CLASS           PIC X(4).
           05  AUDF-CREATED-BY            PIC X(12).
           05  AUDF-PERIL-CODE            PIC X(4).
           05  AUDF-STATUS-CODE           PIC X(3).
           05  AUDF-PRIORITY              PIC S9(9) COMP.
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-FILLER          PIC X(36).
