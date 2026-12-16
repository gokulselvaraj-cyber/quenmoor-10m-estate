      * ==================================================================
      * COPYBOOK : RETM06ZK - NORDIC1MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM06ZK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-BROKER-REF            PIC X(14).
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-PORT-OF-DISCHARGE     PIC X(5).
           05  RETM-SETTLEMENT-DATE       PIC 9(8).
           05  RETM-SETTLEMENT-DATE-R REDEFINES RETM-SETTLEMENT-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETM-APPROVED-FLAG         PIC X.
           05  RETM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETM-REMARKS               PIC X(120).
           05  RETM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETM-STATUS-CODE           PIC X(3).
           05  RETM-FILLER          PIC X(24).
