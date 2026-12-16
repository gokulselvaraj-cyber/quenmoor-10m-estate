      * ==================================================================
      * COPYBOOK : RECL021B - AMER LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL021B.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-REMARKS               PIC X(120).
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-PERIL-CODE            PIC X(4).
           05  RECL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECL-CONTACT-EMAIL         PIC X(80).
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-CANCELLED-FLAG        PIC X.
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-FILLER          PIC X(39).
