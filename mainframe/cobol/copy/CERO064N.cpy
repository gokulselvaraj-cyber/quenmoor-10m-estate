      * ==================================================================
      * COPYBOOK : CERO064N - AMER1OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO064N.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(12).
           05  CERO-CANCELLED-FLAG        PIC X.
           05  CERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-BROKER-REF            PIC X(14).
           05  CERO-CURRENCY-CODE         PIC X(3).
           05  CERO-APPROVED-FLAG         PIC X.
           05  CERO-VOYAGE-REF            PIC X(16).
           05  CERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERO-CREATED-BY            PIC X(12).
           05  CERO-CONTACT-EMAIL         PIC X(80).
           05  CERO-LIEN-FLAG             PIC X.
           05  CERO-STATUS-CODE           PIC X(3).
           05  CERO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERO-FILLER          PIC X(39).
