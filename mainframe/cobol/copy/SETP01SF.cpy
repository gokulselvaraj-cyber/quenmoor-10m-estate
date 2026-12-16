      * ==================================================================
      * COPYBOOK : SETP01SF - AMER PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP01SF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(16).
           05  SETP-COUNTRY-CODE          PIC X(2).
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-LIEN-FLAG             PIC X.
           05  SETP-CURRENCY-CODE         PIC X(3).
           05  SETP-PRIORITY              PIC S9(9) COMP.
           05  SETP-QUANTITY              PIC S9(9) COMP.
           05  SETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-FILLER          PIC X(31).
