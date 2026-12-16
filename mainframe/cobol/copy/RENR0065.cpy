      * ==================================================================
      * COPYBOOK : RENR0065 - REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR0065.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(10).
           05  RENR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENR-EXPIRY-DATE           PIC 9(8).
           05  RENR-EXPIRY-DATE-R REDEFINES RENR-EXPIRY-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-APPROVED-FLAG         PIC X.
           05  RENR-VOYAGE-REF            PIC X(16).
           05  RENR-EFFECTIVE-DATE        PIC 9(8).
           05  RENR-EFFECTIVE-DATE-R REDEFINES RENR-EFFECTIVE-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-CURRENCY-CODE         PIC X(3).
           05  RENR-VESSEL-NAME           PIC X(40).
           05  RENR-LIEN-FLAG             PIC X.
           05  RENR-BROKER-REF            PIC X(14).
           05  RENR-FILLER          PIC X(21).
