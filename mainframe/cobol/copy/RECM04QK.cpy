      * ==================================================================
      * COPYBOOK : RECM04QK - LEVANT MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM04QK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-STATUS-CODE           PIC X(3).
           05  RECM-EXPIRY-DATE           PIC 9(8).
           05  RECM-EXPIRY-DATE-R REDEFINES RECM-EXPIRY-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-PERIL-CODE            PIC X(4).
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-CREATED-TS            PIC X(26).
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-FILLER          PIC X(36).
