      * ==================================================================
      * COPYBOOK : RENT068H - AMER1TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT068H.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(12).
           05  RENT-TREATY-REF            PIC X(12).
           05  RENT-CURRENCY-CODE         PIC X(3).
           05  RENT-SETTLEMENT-DATE       PIC 9(8).
           05  RENT-SETTLEMENT-DATE-R REDEFINES RENT-SETTLEMENT-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENT-SURVEYOR-REF          PIC X(12).
           05  RENT-PORT-OF-DISCHARGE     PIC X(5).
           05  RENT-FILLER          PIC X(33).
