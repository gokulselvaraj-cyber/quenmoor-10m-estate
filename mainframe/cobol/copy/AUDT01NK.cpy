      * ==================================================================
      * COPYBOOK : AUDT01NK - APAC TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT01NK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(12).
           05  AUDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDT-LIEN-FLAG             PIC X.
           05  AUDT-CANCELLED-FLAG        PIC X.
           05  AUDT-CREATED-TS            PIC X(26).
           05  AUDT-PORT-OF-LOADING       PIC X(5).
           05  AUDT-BROKER-REF            PIC X(14).
           05  AUDT-SETTLEMENT-DATE       PIC 9(8).
           05  AUDT-SETTLEMENT-DATE-R REDEFINES AUDT-SETTLEMENT-DATE.
               10  AUDT-YYYY  PIC 9(4).
               10  AUDT-MM    PIC 99.
               10  AUDT-DD    PIC 99.
           05  AUDT-UPDATED-TS            PIC X(26).
           05  AUDT-REMARKS               PIC X(120).
           05  AUDT-STATUS-CODE           PIC X(3).
           05  AUDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDT-FILLER          PIC X(24).
