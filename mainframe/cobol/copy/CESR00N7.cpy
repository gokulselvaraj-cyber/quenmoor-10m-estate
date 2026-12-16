      * ==================================================================
      * COPYBOOK : CESR00N7 - EMEA REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR00N7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(12).
           05  CESR-EFFECTIVE-DATE        PIC 9(8).
           05  CESR-EFFECTIVE-DATE-R REDEFINES CESR-EFFECTIVE-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-CURRENCY-CODE         PIC X(3).
           05  CESR-CONTACT-EMAIL         PIC X(80).
           05  CESR-TREATY-REF            PIC X(12).
           05  CESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESR-UPDATED-TS            PIC X(26).
           05  CESR-PERIL-CODE            PIC X(4).
           05  CESR-VESSEL-NAME           PIC X(40).
           05  CESR-BROKER-REF            PIC X(14).
           05  CESR-CREATED-TS            PIC X(26).
           05  CESR-FILLER          PIC X(35).
