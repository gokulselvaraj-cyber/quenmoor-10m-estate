      * ==================================================================
      * COPYBOOK : EXCO04AR - BALTIC OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO04AR.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-COUNTRY-CODE          PIC X(2).
           05  EXCO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-CREATED-BY            PIC X(12).
           05  EXCO-FILLER          PIC X(19).
