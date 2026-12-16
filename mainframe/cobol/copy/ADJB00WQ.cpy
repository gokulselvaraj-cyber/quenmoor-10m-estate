      * ==================================================================
      * COPYBOOK : ADJB00WQ - EMEA BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB00WQ.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(12).
           05  ADJB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJB-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJB-SETTLEMENT-DATE       PIC 9(8).
           05  ADJB-SETTLEMENT-DATE-R REDEFINES ADJB-SETTLEMENT-DATE.
               10  ADJB-YYYY  PIC 9(4).
               10  ADJB-MM    PIC 99.
               10  ADJB-DD    PIC 99.
           05  ADJB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJB-STATUS-CODE           PIC X(3).
           05  ADJB-CURRENCY-CODE         PIC X(3).
           05  ADJB-PRIORITY              PIC S9(9) COMP.
           05  ADJB-INSURED-NAME          PIC X(60).
           05  ADJB-REMARKS               PIC X(120).
           05  ADJB-QUANTITY              PIC S9(9) COMP.
           05  ADJB-VOYAGE-REF            PIC X(16).
           05  ADJB-FILLER          PIC X(18).
