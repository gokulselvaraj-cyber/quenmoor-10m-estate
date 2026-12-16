      * ==================================================================
      * COPYBOOK : RESB03ZV - BALTIC BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB03ZV.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(12).
           05  RESB-PERIL-CODE            PIC X(4).
           05  RESB-EXPIRY-DATE           PIC 9(8).
           05  RESB-EXPIRY-DATE-R REDEFINES RESB-EXPIRY-DATE.
               10  RESB-YYYY  PIC 9(4).
               10  RESB-MM    PIC 99.
               10  RESB-DD    PIC 99.
           05  RESB-VOYAGE-REF            PIC X(16).
           05  RESB-REMARKS               PIC X(120).
           05  RESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESB-UPDATED-TS            PIC X(26).
           05  RESB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESB-COUNTRY-CODE          PIC X(2).
           05  RESB-VESSEL-NAME           PIC X(40).
           05  RESB-PORT-OF-LOADING       PIC X(5).
           05  RESB-FILLER          PIC X(35).
