      * ==================================================================
      * COPYBOOK : AUDS04UK - LEVANT STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS04UK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(10).
           05  AUDS-QUANTITY              PIC S9(9) COMP.
           05  AUDS-VESSEL-NAME           PIC X(40).
           05  AUDS-UPDATED-TS            PIC X(26).
           05  AUDS-SURVEYOR-REF          PIC X(12).
           05  AUDS-TREATY-REF            PIC X(12).
           05  AUDS-EXPIRY-DATE           PIC 9(8).
           05  AUDS-EXPIRY-DATE-R REDEFINES AUDS-EXPIRY-DATE.
               10  AUDS-YYYY  PIC 9(4).
               10  AUDS-MM    PIC 99.
               10  AUDS-DD    PIC 99.
           05  AUDS-APPROVED-FLAG         PIC X.
           05  AUDS-FILLER          PIC X(36).
