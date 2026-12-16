      * ==================================================================
      * COPYBOOK : INSO01QA - AMER OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO01QA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-PRIORITY              PIC S9(9) COMP.
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-SETTLEMENT-DATE       PIC 9(8).
           05  INSO-SETTLEMENT-DATE-R REDEFINES INSO-SETTLEMENT-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-VESSEL-NAME           PIC X(40).
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-FILLER          PIC X(26).
