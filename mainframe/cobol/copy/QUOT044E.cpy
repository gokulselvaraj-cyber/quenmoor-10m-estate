      * ==================================================================
      * COPYBOOK : QUOT044E - BALTIC TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT044E.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(16).
           05  QUOT-VOYAGE-REF            PIC X(16).
           05  QUOT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOT-SETTLEMENT-DATE       PIC 9(8).
           05  QUOT-SETTLEMENT-DATE-R REDEFINES QUOT-SETTLEMENT-DATE.
               10  QUOT-YYYY  PIC 9(4).
               10  QUOT-MM    PIC 99.
               10  QUOT-DD    PIC 99.
           05  QUOT-VESSEL-NAME           PIC X(40).
           05  QUOT-INSURED-NAME          PIC X(60).
           05  QUOT-CURRENCY-CODE         PIC X(3).
           05  QUOT-PRIORITY              PIC S9(9) COMP.
           05  QUOT-CONTACT-EMAIL         PIC X(80).
           05  QUOT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOT-UPDATED-TS            PIC X(26).
           05  QUOT-FILLER          PIC X(30).
