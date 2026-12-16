      * ==================================================================
      * COPYBOOK : SALR07QX - IBERIA1REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR07QX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(10).
           05  SALR-STATUS-CODE           PIC X(3).
           05  SALR-CURRENCY-CODE         PIC X(3).
           05  SALR-EFFECTIVE-DATE        PIC 9(8).
           05  SALR-EFFECTIVE-DATE-R REDEFINES SALR-EFFECTIVE-DATE.
               10  SALR-YYYY  PIC 9(4).
               10  SALR-MM    PIC 99.
               10  SALR-DD    PIC 99.
           05  SALR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALR-PERIL-CODE            PIC X(4).
           05  SALR-VOYAGE-REF            PIC X(16).
           05  SALR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALR-UPDATED-TS            PIC X(26).
           05  SALR-PORT-OF-DISCHARGE     PIC X(5).
           05  SALR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALR-FILLER          PIC X(25).
