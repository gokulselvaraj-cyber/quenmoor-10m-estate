      * ==================================================================
      * COPYBOOK : CLAR02C6 - NORDIC REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR02C6.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-CANCELLED-FLAG        PIC X.
           05  CLAR-SURVEYOR-REF          PIC X(12).
           05  CLAR-EFFECTIVE-DATE        PIC 9(8).
           05  CLAR-EFFECTIVE-DATE-R REDEFINES CLAR-EFFECTIVE-DATE.
               10  CLAR-YYYY  PIC 9(4).
               10  CLAR-MM    PIC 99.
               10  CLAR-DD    PIC 99.
           05  CLAR-LIEN-FLAG             PIC X.
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-CONTACT-EMAIL         PIC X(80).
           05  CLAR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-CREATED-TS            PIC X(26).
           05  CLAR-FILLER          PIC X(22).
