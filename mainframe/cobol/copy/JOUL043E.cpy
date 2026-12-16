      * ==================================================================
      * COPYBOOK : JOUL043E - BALTIC LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL043E.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(10).
           05  JOUL-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUL-SETTLEMENT-DATE       PIC 9(8).
           05  JOUL-SETTLEMENT-DATE-R REDEFINES JOUL-SETTLEMENT-DATE.
               10  JOUL-YYYY  PIC 9(4).
               10  JOUL-MM    PIC 99.
               10  JOUL-DD    PIC 99.
           05  JOUL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUL-CREATED-BY            PIC X(12).
           05  JOUL-QUANTITY              PIC S9(9) COMP.
           05  JOUL-STATUS-CODE           PIC X(3).
           05  JOUL-INSURED-NAME          PIC X(60).
           05  JOUL-APPROVED-FLAG         PIC X.
           05  JOUL-COUNTRY-CODE          PIC X(2).
           05  JOUL-UPDATED-TS            PIC X(26).
           05  JOUL-FILLER          PIC X(18).
