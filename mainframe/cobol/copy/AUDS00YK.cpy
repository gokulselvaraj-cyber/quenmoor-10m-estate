      * ==================================================================
      * COPYBOOK : AUDS00YK - EMEA STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS00YK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(12).
           05  AUDS-INSURED-NAME          PIC X(60).
           05  AUDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDS-TREATY-REF            PIC X(12).
           05  AUDS-VOYAGE-REF            PIC X(16).
           05  AUDS-CREATED-TS            PIC X(26).
           05  AUDS-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDS-EXPIRY-DATE           PIC 9(8).
           05  AUDS-EXPIRY-DATE-R REDEFINES AUDS-EXPIRY-DATE.
               10  AUDS-YYYY  PIC 9(4).
               10  AUDS-MM    PIC 99.
               10  AUDS-DD    PIC 99.
           05  AUDS-FILLER          PIC X(36).
