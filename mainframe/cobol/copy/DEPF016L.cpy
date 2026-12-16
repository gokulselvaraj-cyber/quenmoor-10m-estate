      * ==================================================================
      * COPYBOOK : DEPF016L - APAC FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF016L.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(16).
           05  DEPF-PERIL-CODE            PIC X(4).
           05  DEPF-SETTLEMENT-DATE       PIC 9(8).
           05  DEPF-SETTLEMENT-DATE-R REDEFINES DEPF-SETTLEMENT-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-VOYAGE-REF            PIC X(16).
           05  DEPF-STATUS-CODE           PIC X(3).
           05  DEPF-UPDATED-TS            PIC X(26).
           05  DEPF-PORT-OF-LOADING       PIC X(5).
           05  DEPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPF-CURRENCY-CODE         PIC X(3).
           05  DEPF-FILLER          PIC X(37).
