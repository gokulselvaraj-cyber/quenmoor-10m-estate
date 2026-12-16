      * ==================================================================
      * COPYBOOK : RENB00RT - EMEA BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB00RT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-TREATY-REF            PIC X(12).
           05  RENB-CURRENCY-CODE         PIC X(3).
           05  RENB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENB-CREATED-TS            PIC X(26).
           05  RENB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENB-QUANTITY              PIC S9(9) COMP.
           05  RENB-LIEN-FLAG             PIC X.
           05  RENB-PERIL-CODE            PIC X(4).
           05  RENB-UPDATED-TS            PIC X(26).
           05  RENB-CANCELLED-FLAG        PIC X.
           05  RENB-CONTACT-EMAIL         PIC X(80).
           05  RENB-VOYAGE-REF            PIC X(16).
           05  RENB-FILLER          PIC X(33).
