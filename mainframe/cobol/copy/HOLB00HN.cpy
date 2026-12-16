      * ==================================================================
      * COPYBOOK : HOLB00HN - BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB00HN.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLB-VOYAGE-REF            PIC X(16).
           05  HOLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLB-COUNTRY-CODE          PIC X(2).
           05  HOLB-PORT-OF-LOADING       PIC X(5).
           05  HOLB-VESSEL-NAME           PIC X(40).
           05  HOLB-EXPIRY-DATE           PIC 9(8).
           05  HOLB-EXPIRY-DATE-R REDEFINES HOLB-EXPIRY-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-UPDATED-TS            PIC X(26).
           05  HOLB-REMARKS               PIC X(120).
           05  HOLB-STATUS-CODE           PIC X(3).
           05  HOLB-CARGO-CLASS           PIC X(4).
           05  HOLB-FILLER          PIC X(27).
