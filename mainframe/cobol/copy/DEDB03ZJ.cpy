      * ==================================================================
      * COPYBOOK : DEDB03ZJ - BALTIC BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB03ZJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(16).
           05  DEDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-TREATY-REF            PIC X(12).
           05  DEDB-VOYAGE-REF            PIC X(16).
           05  DEDB-CANCELLED-FLAG        PIC X.
           05  DEDB-PERIL-CODE            PIC X(4).
           05  DEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDB-LIEN-FLAG             PIC X.
           05  DEDB-CREATED-BY            PIC X(12).
           05  DEDB-CONTACT-EMAIL         PIC X(80).
           05  DEDB-FILLER          PIC X(23).
