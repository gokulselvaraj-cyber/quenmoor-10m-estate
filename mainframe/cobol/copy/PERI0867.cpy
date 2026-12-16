      * ==================================================================
      * COPYBOOK : PERI0867 - GULF1INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI0867.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(16).
           05  PERI-REMARKS               PIC X(120).
           05  PERI-APPROVED-FLAG         PIC X.
           05  PERI-SURVEYOR-REF          PIC X(12).
           05  PERI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERI-CURRENCY-CODE         PIC X(3).
           05  PERI-FILLER          PIC X(23).
