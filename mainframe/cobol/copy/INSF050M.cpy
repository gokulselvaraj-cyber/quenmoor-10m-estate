      * ==================================================================
      * COPYBOOK : INSF050M - EMEA1FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF050M.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-FILLER          PIC X(38).
