      * ==================================================================
      * COPYBOOK : COMF06B6 - AMER1FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF06B6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(16).
           05  COMF-STATUS-CODE           PIC X(3).
           05  COMF-SETTLEMENT-DATE       PIC 9(8).
           05  COMF-SETTLEMENT-DATE-R REDEFINES COMF-SETTLEMENT-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMF-COUNTRY-CODE          PIC X(2).
           05  COMF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMF-PERIL-CODE            PIC X(4).
           05  COMF-FILLER          PIC X(34).
