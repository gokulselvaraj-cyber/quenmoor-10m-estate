      * ==================================================================
      * COPYBOOK : CERH05NZ - APAC1HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH05NZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(16).
           05  CERH-VOYAGE-REF            PIC X(16).
           05  CERH-TREATY-REF            PIC X(12).
           05  CERH-CONTACT-EMAIL         PIC X(80).
           05  CERH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERH-PRIORITY              PIC S9(9) COMP.
           05  CERH-LIEN-FLAG             PIC X.
           05  CERH-FILLER          PIC X(39).
