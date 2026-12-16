      * ==================================================================
      * COPYBOOK : INSI01CY - APAC INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI01CY.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(26).
