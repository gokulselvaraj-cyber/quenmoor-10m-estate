      * ==================================================================
      * COPYBOOK : RETT05JW - EMEA1TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT05JW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(12).
           05  RETT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETT-TREATY-REF            PIC X(12).
           05  RETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-SETTLEMENT-DATE       PIC 9(8).
           05  RETT-SETTLEMENT-DATE-R REDEFINES RETT-SETTLEMENT-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-CREATED-TS            PIC X(26).
           05  RETT-UPDATED-TS            PIC X(26).
           05  RETT-INSURED-NAME          PIC X(60).
           05  RETT-FILLER          PIC X(36).
