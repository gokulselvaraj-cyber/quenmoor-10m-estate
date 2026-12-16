      * ==================================================================
      * COPYBOOK : CEST04HJ - LEVANT TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST04HJ.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(16).
           05  CEST-CREATED-BY            PIC X(12).
           05  CEST-PORT-OF-LOADING       PIC X(5).
           05  CEST-SETTLEMENT-DATE       PIC 9(8).
           05  CEST-SETTLEMENT-DATE-R REDEFINES CEST-SETTLEMENT-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-EXPIRY-DATE           PIC 9(8).
           05  CEST-EXPIRY-DATE-R REDEFINES CEST-EXPIRY-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-VOYAGE-REF            PIC X(16).
           05  CEST-CURRENCY-CODE         PIC X(3).
           05  CEST-VESSEL-NAME           PIC X(40).
           05  CEST-PRIORITY              PIC S9(9) COMP.
           05  CEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CEST-TREATY-REF            PIC X(12).
           05  CEST-FILLER          PIC X(23).
