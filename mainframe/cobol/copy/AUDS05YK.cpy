      * ==================================================================
      * COPYBOOK : AUDS05YK - APAC1STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS05YK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(16).
           05  AUDS-SURVEYOR-REF          PIC X(12).
           05  AUDS-REMARKS               PIC X(120).
           05  AUDS-PERIL-CODE            PIC X(4).
           05  AUDS-EXPIRY-DATE           PIC 9(8).
           05  AUDS-EXPIRY-DATE-R REDEFINES AUDS-EXPIRY-DATE.
               10  AUDS-YYYY  PIC 9(4).
               10  AUDS-MM    PIC 99.
               10  AUDS-DD    PIC 99.
           05  AUDS-BROKER-REF            PIC X(14).
           05  AUDS-APPROVED-FLAG         PIC X.
           05  AUDS-UPDATED-TS            PIC X(26).
           05  AUDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDS-VESSEL-NAME           PIC X(40).
           05  AUDS-PRIORITY              PIC S9(9) COMP.
           05  AUDS-FILLER          PIC X(36).
