      * ==================================================================
      * COPYBOOK : RENP01P5 - AMER PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP01P5.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(12).
           05  RENP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENP-PRIORITY              PIC S9(9) COMP.
           05  RENP-CREATED-TS            PIC X(26).
           05  RENP-STATUS-CODE           PIC X(3).
           05  RENP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENP-CONTACT-EMAIL         PIC X(80).
           05  RENP-PORT-OF-LOADING       PIC X(5).
           05  RENP-FILLER          PIC X(33).
