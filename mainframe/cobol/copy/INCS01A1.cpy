      * ==================================================================
      * COPYBOOK : INCS01A1 - APAC STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS01A1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(10).
           05  INCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCS-PRIORITY              PIC S9(9) COMP.
           05  INCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-PERIL-CODE            PIC X(4).
           05  INCS-APPROVED-FLAG         PIC X.
           05  INCS-EXPIRY-DATE           PIC 9(8).
           05  INCS-EXPIRY-DATE-R REDEFINES INCS-EXPIRY-DATE.
               10  INCS-YYYY  PIC 9(4).
               10  INCS-MM    PIC 99.
               10  INCS-DD    PIC 99.
           05  INCS-INSURED-NAME          PIC X(60).
           05  INCS-FILLER          PIC X(17).
