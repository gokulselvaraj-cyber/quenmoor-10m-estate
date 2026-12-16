      * ==================================================================
      * COPYBOOK : RECF04FZ - BALTIC FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF04FZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(12).
           05  RECF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECF-SETTLEMENT-DATE       PIC 9(8).
           05  RECF-SETTLEMENT-DATE-R REDEFINES RECF-SETTLEMENT-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECF-EFFECTIVE-DATE        PIC 9(8).
           05  RECF-EFFECTIVE-DATE-R REDEFINES RECF-EFFECTIVE-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-BROKER-REF            PIC X(14).
           05  RECF-EXPIRY-DATE           PIC 9(8).
           05  RECF-EXPIRY-DATE-R REDEFINES RECF-EXPIRY-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-VOYAGE-REF            PIC X(16).
           05  RECF-REMARKS               PIC X(120).
           05  RECF-FILLER          PIC X(39).
