      * ==================================================================
      * COPYBOOK : RETT03BW - IBERIA TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT03BW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(10).
           05  RETT-CONTACT-EMAIL         PIC X(80).
           05  RETT-INSURED-NAME          PIC X(60).
           05  RETT-CURRENCY-CODE         PIC X(3).
           05  RETT-PRIORITY              PIC S9(9) COMP.
           05  RETT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETT-PERIL-CODE            PIC X(4).
           05  RETT-SETTLEMENT-DATE       PIC 9(8).
           05  RETT-SETTLEMENT-DATE-R REDEFINES RETT-SETTLEMENT-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-CREATED-TS            PIC X(26).
           05  RETT-UPDATED-TS            PIC X(26).
           05  RETT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETT-FILLER          PIC X(36).
