      * ==================================================================
      * COPYBOOK : POLO06MC - AMER1OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO06MC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(10).
           05  POLO-PERIL-CODE            PIC X(4).
           05  POLO-BROKER-REF            PIC X(14).
           05  POLO-PORT-OF-LOADING       PIC X(5).
           05  POLO-LINE-COUNT            PIC S9(9) COMP.
           05  POLO-INSURED-NAME          PIC X(60).
           05  POLO-CREATED-BY            PIC X(12).
           05  POLO-CONTACT-EMAIL         PIC X(80).
           05  POLO-CANCELLED-FLAG        PIC X.
           05  POLO-PRIORITY              PIC S9(9) COMP.
           05  POLO-QUANTITY              PIC S9(9) COMP.
           05  POLO-FILLER          PIC X(28).
