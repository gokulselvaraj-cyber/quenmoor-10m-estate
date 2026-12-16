      * ==================================================================
      * COPYBOOK : MANM04LB - LEVANT MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM04LB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(12).
           05  MANM-TREATY-REF            PIC X(12).
           05  MANM-VESSEL-NAME           PIC X(40).
           05  MANM-APPROVED-FLAG         PIC X.
           05  MANM-SETTLEMENT-DATE       PIC 9(8).
           05  MANM-SETTLEMENT-DATE-R REDEFINES MANM-SETTLEMENT-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-CREATED-TS            PIC X(26).
           05  MANM-BROKER-REF            PIC X(14).
           05  MANM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANM-PRIORITY              PIC S9(9) COMP.
           05  MANM-FILLER          PIC X(39).
