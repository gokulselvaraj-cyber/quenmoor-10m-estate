      * ==================================================================
      * COPYBOOK : ADJF04AE - BALTIC FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF04AE.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(10).
           05  ADJF-COUNTRY-CODE          PIC X(2).
           05  ADJF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJF-TREATY-REF            PIC X(12).
           05  ADJF-PERIL-CODE            PIC X(4).
           05  ADJF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJF-PRIORITY              PIC S9(9) COMP.
           05  ADJF-CURRENCY-CODE         PIC X(3).
           05  ADJF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJF-FILLER          PIC X(30).
