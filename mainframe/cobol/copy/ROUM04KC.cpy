      * ==================================================================
      * COPYBOOK : ROUM04KC - LEVANT MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM04KC.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(16).
           05  ROUM-UPDATED-TS            PIC X(26).
           05  ROUM-LIEN-FLAG             PIC X.
           05  ROUM-QUANTITY              PIC S9(9) COMP.
           05  ROUM-REMARKS               PIC X(120).
           05  ROUM-BROKER-REF            PIC X(14).
           05  ROUM-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUM-PRIORITY              PIC S9(9) COMP.
           05  ROUM-CONTACT-EMAIL         PIC X(80).
           05  ROUM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUM-TREATY-REF            PIC X(12).
           05  ROUM-FILLER          PIC X(28).
