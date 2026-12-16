      * ==================================================================
      * COPYBOOK : RENF02HH - NORDIC FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF02HH.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(10).
           05  RENF-CURRENCY-CODE         PIC X(3).
           05  RENF-PORT-OF-DISCHARGE     PIC X(5).
           05  RENF-APPROVED-FLAG         PIC X.
           05  RENF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENF-PERIL-CODE            PIC X(4).
           05  RENF-CONTACT-EMAIL         PIC X(80).
           05  RENF-CANCELLED-FLAG        PIC X.
           05  RENF-REMARKS               PIC X(120).
           05  RENF-FILLER          PIC X(21).
