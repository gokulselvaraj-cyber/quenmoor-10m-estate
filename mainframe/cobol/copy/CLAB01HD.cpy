      * ==================================================================
      * COPYBOOK : CLAB01HD - APAC BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB01HD.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-EXPIRY-DATE           PIC 9(8).
           05  CLAB-EXPIRY-DATE-R REDEFINES CLAB-EXPIRY-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-CREATED-BY            PIC X(12).
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-FILLER          PIC X(17).
