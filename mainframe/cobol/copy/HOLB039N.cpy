      * ==================================================================
      * COPYBOOK : HOLB039N - IBERIA BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB039N.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(16).
           05  HOLB-APPROVED-FLAG         PIC X.
           05  HOLB-CONTACT-EMAIL         PIC X(80).
           05  HOLB-EXPIRY-DATE           PIC 9(8).
           05  HOLB-EXPIRY-DATE-R REDEFINES HOLB-EXPIRY-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-VOYAGE-REF            PIC X(16).
           05  HOLB-TREATY-REF            PIC X(12).
           05  HOLB-CREATED-TS            PIC X(26).
           05  HOLB-PERIL-CODE            PIC X(4).
           05  HOLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLB-CREATED-BY            PIC X(12).
           05  HOLB-PRIORITY              PIC S9(9) COMP.
           05  HOLB-FILLER          PIC X(27).
