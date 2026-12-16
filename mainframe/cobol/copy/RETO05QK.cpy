      * ==================================================================
      * COPYBOOK : RETO05QK - APAC1OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO05QK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(12).
           05  RETO-PRIORITY              PIC S9(9) COMP.
           05  RETO-PERIL-CODE            PIC X(4).
           05  RETO-LINE-COUNT            PIC S9(9) COMP.
           05  RETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETO-UPDATED-TS            PIC X(26).
           05  RETO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETO-TREATY-REF            PIC X(12).
           05  RETO-STATUS-CODE           PIC X(3).
           05  RETO-CREATED-BY            PIC X(12).
           05  RETO-CURRENCY-CODE         PIC X(3).
           05  RETO-FILLER          PIC X(36).
