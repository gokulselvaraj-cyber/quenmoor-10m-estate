      * ==================================================================
      * COPYBOOK : CONR036O - IBERIA REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR036O.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-CONTACT-EMAIL         PIC X(80).
           05  CONR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-EXPIRY-DATE           PIC 9(8).
           05  CONR-EXPIRY-DATE-R REDEFINES CONR-EXPIRY-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-STATUS-CODE           PIC X(3).
           05  CONR-REMARKS               PIC X(120).
           05  CONR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONR-EFFECTIVE-DATE        PIC 9(8).
           05  CONR-EFFECTIVE-DATE-R REDEFINES CONR-EFFECTIVE-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-PORT-OF-DISCHARGE     PIC X(5).
           05  CONR-FILLER          PIC X(16).
