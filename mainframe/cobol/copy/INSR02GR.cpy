      * ==================================================================
      * COPYBOOK : INSR02GR - NORDIC REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR02GR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-CARGO-CLASS           PIC X(4).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-SETTLEMENT-DATE       PIC 9(8).
           05  INSR-SETTLEMENT-DATE-R REDEFINES INSR-SETTLEMENT-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-REMARKS               PIC X(120).
           05  INSR-PORT-OF-DISCHARGE     PIC X(5).
           05  INSR-CURRENCY-CODE         PIC X(3).
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-VOYAGE-REF            PIC X(16).
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-COUNTRY-CODE          PIC X(2).
           05  INSR-FILLER          PIC X(19).
