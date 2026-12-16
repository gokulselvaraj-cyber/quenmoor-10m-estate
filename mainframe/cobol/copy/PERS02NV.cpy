      * ==================================================================
      * COPYBOOK : PERS02NV - NORDIC STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS02NV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(10).
           05  PERS-PORT-OF-DISCHARGE     PIC X(5).
           05  PERS-REMARKS               PIC X(120).
           05  PERS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERS-LIEN-FLAG             PIC X.
           05  PERS-CARGO-CLASS           PIC X(4).
           05  PERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERS-PRIORITY              PIC S9(9) COMP.
           05  PERS-FILLER          PIC X(35).
