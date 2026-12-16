      * ==================================================================
      * COPYBOOK : INSS01EM - APAC STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS01EM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-EXPIRY-DATE           PIC 9(8).
           05  INSS-EXPIRY-DATE-R REDEFINES INSS-EXPIRY-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-REMARKS               PIC X(120).
           05  INSS-LINE-COUNT            PIC S9(9) COMP.
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-FILLER          PIC X(38).
