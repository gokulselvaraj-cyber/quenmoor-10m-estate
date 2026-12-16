      * ==================================================================
      * COPYBOOK : DOCB04VO - LEVANT BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB04VO.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(10).
           05  DOCB-VESSEL-NAME           PIC X(40).
           05  DOCB-STATUS-CODE           PIC X(3).
           05  DOCB-LIEN-FLAG             PIC X.
           05  DOCB-CREATED-BY            PIC X(12).
           05  DOCB-SURVEYOR-REF          PIC X(12).
           05  DOCB-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-APPROVED-FLAG         PIC X.
           05  DOCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCB-CURRENCY-CODE         PIC X(3).
           05  DOCB-REMARKS               PIC X(120).
           05  DOCB-FILLER          PIC X(28).
