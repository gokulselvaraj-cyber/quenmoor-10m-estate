      * ==================================================================
      * COPYBOOK : AUDT05JK - EMEA1TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT05JK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(16).
           05  AUDT-EFFECTIVE-DATE        PIC 9(8).
           05  AUDT-EFFECTIVE-DATE-R REDEFINES AUDT-EFFECTIVE-DATE.
               10  AUDT-YYYY  PIC 9(4).
               10  AUDT-MM    PIC 99.
               10  AUDT-DD    PIC 99.
           05  AUDT-APPROVED-FLAG         PIC X.
           05  AUDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-UPDATED-TS            PIC X(26).
           05  AUDT-CREATED-TS            PIC X(26).
           05  AUDT-VESSEL-NAME           PIC X(40).
           05  AUDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDT-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDT-PORT-OF-LOADING       PIC X(5).
           05  AUDT-STATUS-CODE           PIC X(3).
           05  AUDT-FILLER          PIC X(24).
