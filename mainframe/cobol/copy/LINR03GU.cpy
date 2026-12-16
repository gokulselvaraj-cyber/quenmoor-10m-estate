      * ==================================================================
      * COPYBOOK : LINR03GU - GULF REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR03GU.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(16).
           05  LINR-VOYAGE-REF            PIC X(16).
           05  LINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINR-CONTACT-EMAIL         PIC X(80).
           05  LINR-SETTLEMENT-DATE       PIC 9(8).
           05  LINR-SETTLEMENT-DATE-R REDEFINES LINR-SETTLEMENT-DATE.
               10  LINR-YYYY  PIC 9(4).
               10  LINR-MM    PIC 99.
               10  LINR-DD    PIC 99.
           05  LINR-CURRENCY-CODE         PIC X(3).
           05  LINR-STATUS-CODE           PIC X(3).
           05  LINR-QUANTITY              PIC S9(9) COMP.
           05  LINR-REMARKS               PIC X(120).
           05  LINR-FILLER          PIC X(22).
