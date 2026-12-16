      * ==================================================================
      * COPYBOOK : RETO00QK - EMEA OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO00QK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(12).
           05  RETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETO-REMARKS               PIC X(120).
           05  RETO-PORT-OF-LOADING       PIC X(5).
           05  RETO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETO-COUNTRY-CODE          PIC X(2).
           05  RETO-CREATED-TS            PIC X(26).
           05  RETO-VESSEL-NAME           PIC X(40).
           05  RETO-INSURED-NAME          PIC X(60).
           05  RETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETO-VOYAGE-REF            PIC X(16).
           05  RETO-APPROVED-FLAG         PIC X.
           05  RETO-FILLER          PIC X(36).
