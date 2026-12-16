      * ==================================================================
      * COPYBOOK : EXCR02L1 - NORDIC REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR02L1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-CURRENCY-CODE         PIC X(3).
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-SURVEYOR-REF          PIC X(12).
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-FILLER          PIC X(29).
