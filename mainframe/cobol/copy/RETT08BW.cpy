      * ==================================================================
      * COPYBOOK : RETT08BW - GULF1TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT08BW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(10).
           05  RETT-CONTACT-EMAIL         PIC X(80).
           05  RETT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETT-PERIL-CODE            PIC X(4).
           05  RETT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETT-SURVEYOR-REF          PIC X(12).
           05  RETT-EFFECTIVE-DATE        PIC 9(8).
           05  RETT-EFFECTIVE-DATE-R REDEFINES RETT-EFFECTIVE-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-QUANTITY              PIC S9(9) COMP.
           05  RETT-FILLER          PIC X(36).
