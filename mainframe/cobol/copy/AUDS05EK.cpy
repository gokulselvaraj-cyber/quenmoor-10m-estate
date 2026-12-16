      * ==================================================================
      * COPYBOOK : AUDS05EK - EMEA1STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS05EK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(12).
           05  AUDS-STATUS-CODE           PIC X(3).
           05  AUDS-SETTLEMENT-DATE       PIC 9(8).
           05  AUDS-SETTLEMENT-DATE-R REDEFINES AUDS-SETTLEMENT-DATE.
               10  AUDS-YYYY  PIC 9(4).
               10  AUDS-MM    PIC 99.
               10  AUDS-DD    PIC 99.
           05  AUDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDS-CREATED-TS            PIC X(26).
           05  AUDS-REMARKS               PIC X(120).
           05  AUDS-PRIORITY              PIC S9(9) COMP.
           05  AUDS-INSURED-NAME          PIC X(60).
           05  AUDS-FILLER          PIC X(36).
