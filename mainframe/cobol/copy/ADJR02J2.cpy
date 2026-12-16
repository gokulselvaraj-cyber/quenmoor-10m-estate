      * ==================================================================
      * COPYBOOK : ADJR02J2 - NORDIC REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR02J2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(16).
           05  ADJR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJR-CREATED-TS            PIC X(26).
           05  ADJR-COUNTRY-CODE          PIC X(2).
           05  ADJR-CONTACT-EMAIL         PIC X(80).
           05  ADJR-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJR-BROKER-REF            PIC X(14).
           05  ADJR-UPDATED-TS            PIC X(26).
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJR-FILLER          PIC X(30).
