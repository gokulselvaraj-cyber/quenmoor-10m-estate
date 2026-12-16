      * ==================================================================
      * COPYBOOK : CONB03SC - GULF BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB03SC.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(16).
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-EXPIRY-DATE           PIC 9(8).
           05  CONB-EXPIRY-DATE-R REDEFINES CONB-EXPIRY-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-PERIL-CODE            PIC X(4).
           05  CONB-APPROVED-FLAG         PIC X.
           05  CONB-SETTLEMENT-DATE       PIC 9(8).
           05  CONB-SETTLEMENT-DATE-R REDEFINES CONB-SETTLEMENT-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-COUNTRY-CODE          PIC X(2).
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-VESSEL-NAME           PIC X(40).
           05  CONB-TREATY-REF            PIC X(12).
           05  CONB-FILLER          PIC X(28).
