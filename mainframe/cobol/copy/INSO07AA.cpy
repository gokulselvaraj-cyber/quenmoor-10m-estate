      * ==================================================================
      * COPYBOOK : INSO07AA - IBERIA1OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO07AA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-SETTLEMENT-DATE       PIC 9(8).
           05  INSO-SETTLEMENT-DATE-R REDEFINES INSO-SETTLEMENT-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-REMARKS               PIC X(120).
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-FILLER          PIC X(26).
