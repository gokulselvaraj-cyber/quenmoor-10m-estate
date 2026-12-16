      * ==================================================================
      * COPYBOOK : CONR02MO - NORDIC REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR02MO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-VESSEL-NAME           PIC X(40).
           05  CONR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-CONTACT-EMAIL         PIC X(80).
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-CURRENCY-CODE         PIC X(3).
           05  CONR-TREATY-REF            PIC X(12).
           05  CONR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONR-FILLER          PIC X(16).
