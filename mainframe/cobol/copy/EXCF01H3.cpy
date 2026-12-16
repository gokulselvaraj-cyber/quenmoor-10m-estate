      * ==================================================================
      * COPYBOOK : EXCF01H3 - APAC FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF01H3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCF-QUANTITY              PIC S9(9) COMP.
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-FILLER          PIC X(31).
