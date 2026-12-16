      * ==================================================================
      * COPYBOOK : CONB013A - EMEA BROKER CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB013A.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONTAINER-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(16).
           05  CONB-CURRENCY-CODE         PIC X(3).
           05  CONB-VOYAGE-REF            PIC X(16).
           05  CONB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-INSURED-NAME          PIC X(60).
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-LIEN-FLAG             PIC X.
           05  CONB-PORT-OF-DISCHARGE     PIC X(5).
           05  CONB-REMARKS               PIC X(120).
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-FILLER          PIC X(38).
