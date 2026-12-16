      * ==================================================================
      * COPYBOOK : CONB060C - APAC1BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB060C.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-PORT-OF-LOADING       PIC X(5).
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-CURRENCY-CODE         PIC X(3).
           05  CONB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-FILLER          PIC X(28).
