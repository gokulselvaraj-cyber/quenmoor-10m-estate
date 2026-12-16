      * ==================================================================
      * COPYBOOK : PERS023V - AMER STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS023V.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(12).
           05  PERS-PERIL-CODE            PIC X(4).
           05  PERS-TREATY-REF            PIC X(12).
           05  PERS-COUNTRY-CODE          PIC X(2).
           05  PERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERS-PORT-OF-DISCHARGE     PIC X(5).
           05  PERS-VOYAGE-REF            PIC X(16).
           05  PERS-CREATED-BY            PIC X(12).
           05  PERS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERS-FILLER          PIC X(35).
