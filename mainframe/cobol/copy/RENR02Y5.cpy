      * ==================================================================
      * COPYBOOK : RENR02Y5 - IBERIA REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR02Y5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(10).
           05  RENR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENR-BROKER-REF            PIC X(14).
           05  RENR-PRIORITY              PIC S9(9) COMP.
           05  RENR-INSURED-NAME          PIC X(60).
           05  RENR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENR-EFFECTIVE-DATE        PIC 9(8).
           05  RENR-EFFECTIVE-DATE-R REDEFINES RENR-EFFECTIVE-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-CURRENCY-CODE         PIC X(3).
           05  RENR-COUNTRY-CODE          PIC X(2).
           05  RENR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENR-PERIL-CODE            PIC X(4).
           05  RENR-FILLER          PIC X(21).
