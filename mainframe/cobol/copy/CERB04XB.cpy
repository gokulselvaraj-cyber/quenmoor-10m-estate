      * ==================================================================
      * COPYBOOK : CERB04XB - LEVANT BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB04XB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(12).
           05  CERB-REMARKS               PIC X(120).
           05  CERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERB-VESSEL-NAME           PIC X(40).
           05  CERB-VOYAGE-REF            PIC X(16).
           05  CERB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERB-PORT-OF-LOADING       PIC X(5).
           05  CERB-QUANTITY              PIC S9(9) COMP.
           05  CERB-APPROVED-FLAG         PIC X.
           05  CERB-PRIORITY              PIC S9(9) COMP.
           05  CERB-FILLER          PIC X(39).
