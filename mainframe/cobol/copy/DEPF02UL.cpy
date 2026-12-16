      * ==================================================================
      * COPYBOOK : DEPF02UL - IBERIA FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF02UL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(16).
           05  DEPF-UPDATED-TS            PIC X(26).
           05  DEPF-LINE-COUNT            PIC S9(9) COMP.
           05  DEPF-QUANTITY              PIC S9(9) COMP.
           05  DEPF-STATUS-CODE           PIC X(3).
           05  DEPF-VOYAGE-REF            PIC X(16).
           05  DEPF-BROKER-REF            PIC X(14).
           05  DEPF-CREATED-TS            PIC X(26).
           05  DEPF-SETTLEMENT-DATE       PIC 9(8).
           05  DEPF-SETTLEMENT-DATE-R REDEFINES DEPF-SETTLEMENT-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-FILLER          PIC X(37).
