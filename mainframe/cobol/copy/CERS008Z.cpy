      * ==================================================================
      * COPYBOOK : CERS008Z - STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS008Z.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(10).
           05  CERS-CONTACT-EMAIL         PIC X(80).
           05  CERS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERS-CANCELLED-FLAG        PIC X.
           05  CERS-PORT-OF-DISCHARGE     PIC X(5).
           05  CERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERS-SETTLEMENT-DATE       PIC 9(8).
           05  CERS-SETTLEMENT-DATE-R REDEFINES CERS-SETTLEMENT-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-STATUS-CODE           PIC X(3).
           05  CERS-VOYAGE-REF            PIC X(16).
           05  CERS-PERIL-CODE            PIC X(4).
           05  CERS-CURRENCY-CODE         PIC X(3).
           05  CERS-FILLER          PIC X(27).
