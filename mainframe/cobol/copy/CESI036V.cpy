      * ==================================================================
      * COPYBOOK : CESI036V - IBERIA INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI036V.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(10).
           05  CESI-TREATY-REF            PIC X(12).
           05  CESI-REMARKS               PIC X(120).
           05  CESI-CREATED-BY            PIC X(12).
           05  CESI-SETTLEMENT-DATE       PIC 9(8).
           05  CESI-SETTLEMENT-DATE-R REDEFINES CESI-SETTLEMENT-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-VESSEL-NAME           PIC X(40).
           05  CESI-CONTACT-EMAIL         PIC X(80).
           05  CESI-SURVEYOR-REF          PIC X(12).
           05  CESI-FILLER          PIC X(23).
