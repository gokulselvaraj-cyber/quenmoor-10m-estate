      * ==================================================================
      * COPYBOOK : SURM01L4 - APAC MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM01L4.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(10).
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-CREATED-TS            PIC X(26).
           05  SURM-REMARKS               PIC X(120).
           05  SURM-PORT-OF-LOADING       PIC X(5).
           05  SURM-QUANTITY              PIC S9(9) COMP.
           05  SURM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURM-APPROVED-FLAG         PIC X.
           05  SURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURM-LINE-COUNT            PIC S9(9) COMP.
           05  SURM-FILLER          PIC X(32).
