      * ==================================================================
      * COPYBOOK : COMI03RI - GULF INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI03RI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-CANCELLED-FLAG        PIC X.
           05  COMI-CURRENCY-CODE         PIC X(3).
           05  COMI-PERIL-CODE            PIC X(4).
           05  COMI-PORT-OF-DISCHARGE     PIC X(5).
           05  COMI-VESSEL-NAME           PIC X(40).
           05  COMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMI-APPROVED-FLAG         PIC X.
           05  COMI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMI-FILLER          PIC X(22).
