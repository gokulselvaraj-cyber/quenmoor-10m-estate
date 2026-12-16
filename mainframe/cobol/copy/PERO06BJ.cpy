      * ==================================================================
      * COPYBOOK : PERO06BJ - AMER1OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO06BJ.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(12).
           05  PERO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERO-CREATED-TS            PIC X(26).
           05  PERO-LINE-COUNT            PIC S9(9) COMP.
           05  PERO-INSURED-NAME          PIC X(60).
           05  PERO-STATUS-CODE           PIC X(3).
           05  PERO-PERIL-CODE            PIC X(4).
           05  PERO-CURRENCY-CODE         PIC X(3).
           05  PERO-VOYAGE-REF            PIC X(16).
           05  PERO-FILLER          PIC X(23).
