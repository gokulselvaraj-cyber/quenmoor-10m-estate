      * ==================================================================
      * COPYBOOK : CERH04JZ - LEVANT HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH04JZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(10).
           05  CERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERH-VESSEL-NAME           PIC X(40).
           05  CERH-CANCELLED-FLAG        PIC X.
           05  CERH-VOYAGE-REF            PIC X(16).
           05  CERH-PORT-OF-LOADING       PIC X(5).
           05  CERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERH-CREATED-TS            PIC X(26).
           05  CERH-CONTACT-EMAIL         PIC X(80).
           05  CERH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERH-QUANTITY              PIC S9(9) COMP.
           05  CERH-FILLER          PIC X(39).
