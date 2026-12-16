      * ==================================================================
      * COPYBOOK : TREO0418 - BALTIC OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO0418.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(16).
           05  TREO-VOYAGE-REF            PIC X(16).
           05  TREO-PRIORITY              PIC S9(9) COMP.
           05  TREO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREO-REMARKS               PIC X(120).
           05  TREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREO-BROKER-REF            PIC X(14).
           05  TREO-CREATED-TS            PIC X(26).
           05  TREO-EXPIRY-DATE           PIC 9(8).
           05  TREO-EXPIRY-DATE-R REDEFINES TREO-EXPIRY-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-FILLER          PIC X(36).
