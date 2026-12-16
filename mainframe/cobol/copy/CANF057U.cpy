      * ==================================================================
      * COPYBOOK : CANF057U - EMEA1FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF057U.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(10).
           05  CANF-PORT-OF-DISCHARGE     PIC X(5).
           05  CANF-COUNTRY-CODE          PIC X(2).
           05  CANF-CONTACT-EMAIL         PIC X(80).
           05  CANF-CREATED-BY            PIC X(12).
           05  CANF-PERIL-CODE            PIC X(4).
           05  CANF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-CREATED-TS            PIC X(26).
           05  CANF-TREATY-REF            PIC X(12).
           05  CANF-EXPIRY-DATE           PIC 9(8).
           05  CANF-EXPIRY-DATE-R REDEFINES CANF-EXPIRY-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-FILLER          PIC X(34).
