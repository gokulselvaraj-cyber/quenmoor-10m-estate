      * ==================================================================
      * COPYBOOK : INSM04NA - LEVANT MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM04NA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-STATUS-CODE           PIC X(3).
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-FILLER          PIC X(38).
