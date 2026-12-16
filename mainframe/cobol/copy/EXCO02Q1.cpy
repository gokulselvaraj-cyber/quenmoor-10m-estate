      * ==================================================================
      * COPYBOOK : EXCO02Q1 - NORDIC OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO02Q1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-LINE-COUNT            PIC S9(9) COMP.
           05  EXCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-EXPIRY-DATE           PIC 9(8).
           05  EXCO-EXPIRY-DATE-R REDEFINES EXCO-EXPIRY-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCO-VOYAGE-REF            PIC X(16).
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-PORT-OF-LOADING       PIC X(5).
           05  EXCO-STATUS-CODE           PIC X(3).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-FILLER          PIC X(17).
