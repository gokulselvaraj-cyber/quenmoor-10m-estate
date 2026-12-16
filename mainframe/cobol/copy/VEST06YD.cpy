      * ==================================================================
      * COPYBOOK : VEST06YD - NORDIC1TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST06YD.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(16).
           05  VEST-SURVEYOR-REF          PIC X(12).
           05  VEST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VEST-CONTACT-EMAIL         PIC X(80).
           05  VEST-CREATED-TS            PIC X(26).
           05  VEST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VEST-SETTLEMENT-DATE       PIC 9(8).
           05  VEST-SETTLEMENT-DATE-R REDEFINES VEST-SETTLEMENT-DATE.
               10  VEST-YYYY  PIC 9(4).
               10  VEST-MM    PIC 99.
               10  VEST-DD    PIC 99.
           05  VEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VEST-UPDATED-TS            PIC X(26).
           05  VEST-VESSEL-NAME           PIC X(40).
           05  VEST-FILLER          PIC X(29).
