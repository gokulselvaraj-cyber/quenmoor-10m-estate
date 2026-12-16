      * ==================================================================
      * COPYBOOK : COMI04BI - BALTIC INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI04BI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-CONTACT-EMAIL         PIC X(80).
           05  COMI-SETTLEMENT-DATE       PIC 9(8).
           05  COMI-SETTLEMENT-DATE-R REDEFINES COMI-SETTLEMENT-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-CURRENCY-CODE         PIC X(3).
           05  COMI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMI-APPROVED-FLAG         PIC X.
           05  COMI-QUANTITY              PIC S9(9) COMP.
           05  COMI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMI-FILLER          PIC X(22).
