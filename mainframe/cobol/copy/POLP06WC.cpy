      * ==================================================================
      * COPYBOOK : POLP06WC - NORDIC1PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP06WC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(10).
           05  POLP-CANCELLED-FLAG        PIC X.
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-COUNTRY-CODE          PIC X(2).
           05  POLP-APPROVED-FLAG         PIC X.
           05  POLP-INSURED-NAME          PIC X(60).
           05  POLP-PORT-OF-LOADING       PIC X(5).
           05  POLP-BROKER-REF            PIC X(14).
           05  POLP-PERIL-CODE            PIC X(4).
           05  POLP-FILLER          PIC X(28).
