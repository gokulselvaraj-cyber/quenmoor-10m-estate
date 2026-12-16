      * ==================================================================
      * COPYBOOK : CONB024C - AMER BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB024C.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-VESSEL-NAME           PIC X(40).
           05  CONB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONB-TREATY-REF            PIC X(12).
           05  CONB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-CURRENCY-CODE         PIC X(3).
           05  CONB-COUNTRY-CODE          PIC X(2).
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-EFFECTIVE-DATE        PIC 9(8).
           05  CONB-EFFECTIVE-DATE-R REDEFINES CONB-EFFECTIVE-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-FILLER          PIC X(28).
