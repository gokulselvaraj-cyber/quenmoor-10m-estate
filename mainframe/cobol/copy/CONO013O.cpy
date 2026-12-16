      * ==================================================================
      * COPYBOOK : CONO013O - EMEA OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO013O.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-CREATED-TS            PIC X(26).
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-TREATY-REF            PIC X(12).
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-PERIL-CODE            PIC X(4).
           05  CONO-FILLER          PIC X(28).
