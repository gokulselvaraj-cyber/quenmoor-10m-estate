      * ==================================================================
      * COPYBOOK : COMH01G6 - APAC HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH01G6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-CONTACT-EMAIL         PIC X(80).
           05  COMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMH-UPDATED-TS            PIC X(26).
           05  COMH-QUANTITY              PIC S9(9) COMP.
           05  COMH-CREATED-BY            PIC X(12).
           05  COMH-PRIORITY              PIC S9(9) COMP.
           05  COMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMH-CURRENCY-CODE         PIC X(3).
           05  COMH-CREATED-TS            PIC X(26).
           05  COMH-CANCELLED-FLAG        PIC X.
           05  COMH-FILLER          PIC X(22).
