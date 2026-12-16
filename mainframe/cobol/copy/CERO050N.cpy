      * ==================================================================
      * COPYBOOK : CERO050N - EMEA1OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO050N.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(16).
           05  CERO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERO-CANCELLED-FLAG        PIC X.
           05  CERO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERO-QUANTITY              PIC S9(9) COMP.
           05  CERO-BROKER-REF            PIC X(14).
           05  CERO-PORT-OF-LOADING       PIC X(5).
           05  CERO-FILLER          PIC X(39).
