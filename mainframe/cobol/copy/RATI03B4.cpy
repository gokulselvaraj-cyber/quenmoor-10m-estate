      * ==================================================================
      * COPYBOOK : RATI03B4 - IBERIA INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI03B4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(12).
           05  RATI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATI-INSURED-NAME          PIC X(60).
           05  RATI-SURVEYOR-REF          PIC X(12).
           05  RATI-TREATY-REF            PIC X(12).
           05  RATI-VESSEL-NAME           PIC X(40).
           05  RATI-SETTLEMENT-DATE       PIC 9(8).
           05  RATI-SETTLEMENT-DATE-R REDEFINES RATI-SETTLEMENT-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-CREATED-BY            PIC X(12).
           05  RATI-FILLER          PIC X(32).
