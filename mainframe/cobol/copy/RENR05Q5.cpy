      * ==================================================================
      * COPYBOOK : RENR05Q5 - APAC1REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR05Q5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(16).
           05  RENR-CREATED-BY            PIC X(12).
           05  RENR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENR-PORT-OF-LOADING       PIC X(5).
           05  RENR-EFFECTIVE-DATE        PIC 9(8).
           05  RENR-EFFECTIVE-DATE-R REDEFINES RENR-EFFECTIVE-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-PORT-OF-DISCHARGE     PIC X(5).
           05  RENR-LIEN-FLAG             PIC X.
           05  RENR-REMARKS               PIC X(120).
           05  RENR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENR-CONTACT-EMAIL         PIC X(80).
           05  RENR-SURVEYOR-REF          PIC X(12).
           05  RENR-FILLER          PIC X(21).
