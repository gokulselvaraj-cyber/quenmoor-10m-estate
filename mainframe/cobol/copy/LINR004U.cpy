      * ==================================================================
      * COPYBOOK : LINR004U - REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR004U.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(12).
           05  LINR-BROKER-REF            PIC X(14).
           05  LINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINR-PRIORITY              PIC S9(9) COMP.
           05  LINR-CREATED-TS            PIC X(26).
           05  LINR-LINE-COUNT            PIC S9(9) COMP.
           05  LINR-CURRENCY-CODE         PIC X(3).
           05  LINR-UPDATED-TS            PIC X(26).
           05  LINR-COUNTRY-CODE          PIC X(2).
           05  LINR-SURVEYOR-REF          PIC X(12).
           05  LINR-FILLER          PIC X(22).
