      * ==================================================================
      * COPYBOOK : LINL01PI - AMER LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL01PI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-CONTACT-EMAIL         PIC X(80).
           05  LINL-CURRENCY-CODE         PIC X(3).
           05  LINL-INSURED-NAME          PIC X(60).
           05  LINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-TREATY-REF            PIC X(12).
           05  LINL-SETTLEMENT-DATE       PIC 9(8).
           05  LINL-SETTLEMENT-DATE-R REDEFINES LINL-SETTLEMENT-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-BROKER-REF            PIC X(14).
           05  LINL-PERIL-CODE            PIC X(4).
           05  LINL-FILLER          PIC X(22).
