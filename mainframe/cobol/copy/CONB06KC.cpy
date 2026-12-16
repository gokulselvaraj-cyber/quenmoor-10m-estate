      * ==================================================================
      * COPYBOOK : CONB06KC - AMER1BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB06KC.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-SETTLEMENT-DATE       PIC 9(8).
           05  CONB-SETTLEMENT-DATE-R REDEFINES CONB-SETTLEMENT-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-UPDATED-TS            PIC X(26).
           05  CONB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-PORT-OF-LOADING       PIC X(5).
           05  CONB-VOYAGE-REF            PIC X(16).
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-VESSEL-NAME           PIC X(40).
           05  CONB-FILLER          PIC X(28).
