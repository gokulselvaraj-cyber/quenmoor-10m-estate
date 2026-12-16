      * ==================================================================
      * COPYBOOK : RECI02GB - NORDIC INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI02GB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(16).
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-COUNTRY-CODE          PIC X(2).
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECI-CREATED-TS            PIC X(26).
           05  RECI-PORT-OF-DISCHARGE     PIC X(5).
           05  RECI-PERIL-CODE            PIC X(4).
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-FILLER          PIC X(27).
