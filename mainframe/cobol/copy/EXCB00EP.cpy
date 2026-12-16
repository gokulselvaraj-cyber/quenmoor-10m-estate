      * ==================================================================
      * COPYBOOK : EXCB00EP - BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB00EP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(12).
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-CURRENCY-CODE         PIC X(3).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-PERIL-CODE            PIC X(4).
           05  EXCB-PORT-OF-LOADING       PIC X(5).
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-REMARKS               PIC X(120).
           05  EXCB-TREATY-REF            PIC X(12).
           05  EXCB-FILLER          PIC X(17).
