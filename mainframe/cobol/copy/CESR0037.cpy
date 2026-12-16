      * ==================================================================
      * COPYBOOK : CESR0037 - REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR0037.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(10).
           05  CESR-COUNTRY-CODE          PIC X(2).
           05  CESR-CONTACT-EMAIL         PIC X(80).
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-CREATED-TS            PIC X(26).
           05  CESR-LINE-COUNT            PIC S9(9) COMP.
           05  CESR-EXPIRY-DATE           PIC 9(8).
           05  CESR-EXPIRY-DATE-R REDEFINES CESR-EXPIRY-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-PORT-OF-LOADING       PIC X(5).
           05  CESR-UPDATED-TS            PIC X(26).
           05  CESR-APPROVED-FLAG         PIC X.
           05  CESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESR-FILLER          PIC X(35).
