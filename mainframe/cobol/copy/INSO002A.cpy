      * ==================================================================
      * COPYBOOK : INSO002A - OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO002A.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-LINE-COUNT            PIC S9(9) COMP.
           05  INSO-PORT-OF-LOADING       PIC X(5).
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-FILLER          PIC X(26).
