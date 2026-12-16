      * ==================================================================
      * COPYBOOK : ADJO0602 - APAC1OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO0602.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(12).
           05  ADJO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJO-LINE-COUNT            PIC S9(9) COMP.
           05  ADJO-PORT-OF-LOADING       PIC X(5).
           05  ADJO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJO-STATUS-CODE           PIC X(3).
           05  ADJO-PERIL-CODE            PIC X(4).
           05  ADJO-CONTACT-EMAIL         PIC X(80).
           05  ADJO-COUNTRY-CODE          PIC X(2).
           05  ADJO-FILLER          PIC X(18).
