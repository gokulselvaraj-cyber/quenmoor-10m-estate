      * ==================================================================
      * COPYBOOK : SALR00IX - REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR00IX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(10).
           05  SALR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-PERIL-CODE            PIC X(4).
           05  SALR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALR-PORT-OF-LOADING       PIC X(5).
           05  SALR-CREATED-TS            PIC X(26).
           05  SALR-CREATED-BY            PIC X(12).
           05  SALR-COUNTRY-CODE          PIC X(2).
           05  SALR-VESSEL-NAME           PIC X(40).
           05  SALR-BROKER-REF            PIC X(14).
           05  SALR-SURVEYOR-REF          PIC X(12).
           05  SALR-CURRENCY-CODE         PIC X(3).
           05  SALR-REMARKS               PIC X(120).
           05  SALR-FILLER          PIC X(25).
