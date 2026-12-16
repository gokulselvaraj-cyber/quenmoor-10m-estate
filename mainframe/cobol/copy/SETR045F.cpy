      * ==================================================================
      * COPYBOOK : SETR045F - BALTIC REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR045F.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(10).
           05  SETR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETR-PRIORITY              PIC S9(9) COMP.
           05  SETR-TREATY-REF            PIC X(12).
           05  SETR-PERIL-CODE            PIC X(4).
           05  SETR-COUNTRY-CODE          PIC X(2).
           05  SETR-LIEN-FLAG             PIC X.
           05  SETR-REMARKS               PIC X(120).
           05  SETR-VOYAGE-REF            PIC X(16).
           05  SETR-FILLER          PIC X(19).
