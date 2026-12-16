      * ==================================================================
      * COPYBOOK : LINF05S6 - APAC1FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF05S6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(12).
           05  LINF-VESSEL-NAME           PIC X(40).
           05  LINF-VOYAGE-REF            PIC X(16).
           05  LINF-EXPIRY-DATE           PIC 9(8).
           05  LINF-EXPIRY-DATE-R REDEFINES LINF-EXPIRY-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-CREATED-TS            PIC X(26).
           05  LINF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-PORT-OF-DISCHARGE     PIC X(5).
           05  LINF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINF-FILLER          PIC X(22).
