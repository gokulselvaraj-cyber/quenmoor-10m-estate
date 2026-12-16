      * ==================================================================
      * COPYBOOK : RECM06YK - NORDIC1MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM06YK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-LINE-COUNT            PIC S9(9) COMP.
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-EXPIRY-DATE           PIC 9(8).
           05  RECM-EXPIRY-DATE-R REDEFINES RECM-EXPIRY-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECM-STATUS-CODE           PIC X(3).
           05  RECM-PERIL-CODE            PIC X(4).
           05  RECM-TREATY-REF            PIC X(12).
           05  RECM-REMARKS               PIC X(120).
           05  RECM-BROKER-REF            PIC X(14).
           05  RECM-FILLER          PIC X(36).
