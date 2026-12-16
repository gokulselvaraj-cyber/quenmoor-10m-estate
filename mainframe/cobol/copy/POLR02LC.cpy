      * ==================================================================
      * COPYBOOK : POLR02LC - NORDIC REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR02LC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-CURRENCY-CODE         PIC X(3).
           05  POLR-PERIL-CODE            PIC X(4).
           05  POLR-PRIORITY              PIC S9(9) COMP.
           05  POLR-TREATY-REF            PIC X(12).
           05  POLR-QUANTITY              PIC S9(9) COMP.
           05  POLR-VOYAGE-REF            PIC X(16).
           05  POLR-EXPIRY-DATE           PIC 9(8).
           05  POLR-EXPIRY-DATE-R REDEFINES POLR-EXPIRY-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-UPDATED-TS            PIC X(26).
           05  POLR-CREATED-TS            PIC X(26).
           05  POLR-FILLER          PIC X(16).
