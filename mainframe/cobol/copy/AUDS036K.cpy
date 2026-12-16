      * ==================================================================
      * COPYBOOK : AUDS036K - IBERIA STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS036K.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(12).
           05  AUDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDS-LIEN-FLAG             PIC X.
           05  AUDS-INSURED-NAME          PIC X(60).
           05  AUDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDS-EFFECTIVE-DATE        PIC 9(8).
           05  AUDS-EFFECTIVE-DATE-R REDEFINES AUDS-EFFECTIVE-DATE.
               10  AUDS-YYYY  PIC 9(4).
               10  AUDS-MM    PIC 99.
               10  AUDS-DD    PIC 99.
           05  AUDS-REMARKS               PIC X(120).
           05  AUDS-CURRENCY-CODE         PIC X(3).
           05  AUDS-VOYAGE-REF            PIC X(16).
           05  AUDS-QUANTITY              PIC S9(9) COMP.
           05  AUDS-FILLER          PIC X(36).
