      * ==================================================================
      * COPYBOOK : ADJR05B2 - EMEA1REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR05B2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(10).
           05  ADJR-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJR-STATUS-CODE           PIC X(3).
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-PORT-OF-LOADING       PIC X(5).
           05  ADJR-COUNTRY-CODE          PIC X(2).
           05  ADJR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJR-LINE-COUNT            PIC S9(9) COMP.
           05  ADJR-CONTACT-EMAIL         PIC X(80).
           05  ADJR-FILLER          PIC X(30).
