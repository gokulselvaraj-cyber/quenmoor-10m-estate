      * ==================================================================
      * COPYBOOK : TREO0698 - AMER1OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO0698.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(16).
           05  TREO-INSURED-NAME          PIC X(60).
           05  TREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREO-PERIL-CODE            PIC X(4).
           05  TREO-COUNTRY-CODE          PIC X(2).
           05  TREO-VOYAGE-REF            PIC X(16).
           05  TREO-STATUS-CODE           PIC X(3).
           05  TREO-SETTLEMENT-DATE       PIC 9(8).
           05  TREO-SETTLEMENT-DATE-R REDEFINES TREO-SETTLEMENT-DATE.
               10  TREO-YYYY  PIC 9(4).
               10  TREO-MM    PIC 99.
               10  TREO-DD    PIC 99.
           05  TREO-CARGO-CLASS           PIC X(4).
           05  TREO-BROKER-REF            PIC X(14).
           05  TREO-CURRENCY-CODE         PIC X(3).
           05  TREO-PRIORITY              PIC S9(9) COMP.
           05  TREO-FILLER          PIC X(36).
