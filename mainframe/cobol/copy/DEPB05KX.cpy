      * ==================================================================
      * COPYBOOK : DEPB05KX - APAC1BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB05KX.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(12).
           05  DEPB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPB-STATUS-CODE           PIC X(3).
           05  DEPB-TREATY-REF            PIC X(12).
           05  DEPB-INSURED-NAME          PIC X(60).
           05  DEPB-PORT-OF-LOADING       PIC X(5).
           05  DEPB-VOYAGE-REF            PIC X(16).
           05  DEPB-CURRENCY-CODE         PIC X(3).
           05  DEPB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPB-FILLER          PIC X(25).
