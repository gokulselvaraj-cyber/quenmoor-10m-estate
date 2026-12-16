      * ==================================================================
      * COPYBOOK : PERO06VJ - NORDIC1OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO06VJ.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(10).
           05  PERO-VOYAGE-REF            PIC X(16).
           05  PERO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERO-INSURED-NAME          PIC X(60).
           05  PERO-STATUS-CODE           PIC X(3).
           05  PERO-SURVEYOR-REF          PIC X(12).
           05  PERO-VESSEL-NAME           PIC X(40).
           05  PERO-CANCELLED-FLAG        PIC X.
           05  PERO-REMARKS               PIC X(120).
           05  PERO-UPDATED-TS            PIC X(26).
           05  PERO-PRIORITY              PIC S9(9) COMP.
           05  PERO-FILLER          PIC X(23).
