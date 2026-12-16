      * ==================================================================
      * COPYBOOK : ADJR06F2 - AMER1REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR06F2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(10).
           05  ADJR-TREATY-REF            PIC X(12).
           05  ADJR-COUNTRY-CODE          PIC X(2).
           05  ADJR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJR-LINE-COUNT            PIC S9(9) COMP.
           05  ADJR-BROKER-REF            PIC X(14).
           05  ADJR-SURVEYOR-REF          PIC X(12).
           05  ADJR-CURRENCY-CODE         PIC X(3).
           05  ADJR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-REMARKS               PIC X(120).
           05  ADJR-FILLER          PIC X(30).
