      * ==================================================================
      * COPYBOOK : PRER03HH - GULF REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER03HH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(16).
           05  PRER-CURRENCY-CODE         PIC X(3).
           05  PRER-UPDATED-TS            PIC X(26).
           05  PRER-PRIORITY              PIC S9(9) COMP.
           05  PRER-COUNTRY-CODE          PIC X(2).
           05  PRER-CREATED-TS            PIC X(26).
           05  PRER-CREATED-BY            PIC X(12).
           05  PRER-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRER-FILLER          PIC X(21).
