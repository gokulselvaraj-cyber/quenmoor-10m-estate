      * ==================================================================
      * COPYBOOK : CESR02V7 - IBERIA REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR02V7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(10).
           05  CESR-VESSEL-NAME           PIC X(40).
           05  CESR-PERIL-CODE            PIC X(4).
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-EFFECTIVE-DATE        PIC 9(8).
           05  CESR-EFFECTIVE-DATE-R REDEFINES CESR-EFFECTIVE-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-CONTACT-EMAIL         PIC X(80).
           05  CESR-APPROVED-FLAG         PIC X.
           05  CESR-CREATED-BY            PIC X(12).
           05  CESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESR-COUNTRY-CODE          PIC X(2).
           05  CESR-FILLER          PIC X(35).
