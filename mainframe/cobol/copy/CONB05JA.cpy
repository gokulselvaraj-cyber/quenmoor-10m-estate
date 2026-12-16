      * ==================================================================
      * COPYBOOK : CONB05JA - EMEA1BROKER CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB05JA.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONTAINER-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(16).
           05  CONB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-REMARKS               PIC X(120).
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONB-EFFECTIVE-DATE        PIC 9(8).
           05  CONB-EFFECTIVE-DATE-R REDEFINES CONB-EFFECTIVE-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-SETTLEMENT-DATE       PIC 9(8).
           05  CONB-SETTLEMENT-DATE-R REDEFINES CONB-SETTLEMENT-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-FILLER          PIC X(38).
