      * ==================================================================
      * COPYBOOK : RENB043T - BALTIC BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB043T.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-LIEN-FLAG             PIC X.
           05  RENB-PORT-OF-LOADING       PIC X(5).
           05  RENB-CONTACT-EMAIL         PIC X(80).
           05  RENB-REMARKS               PIC X(120).
           05  RENB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENB-PRIORITY              PIC S9(9) COMP.
           05  RENB-VESSEL-NAME           PIC X(40).
           05  RENB-PORT-OF-DISCHARGE     PIC X(5).
           05  RENB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENB-INSURED-NAME          PIC X(60).
           05  RENB-FILLER          PIC X(33).
