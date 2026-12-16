      * ==================================================================
      * COPYBOOK : AUDT03BK - IBERIA TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT03BK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(10).
           05  AUDT-QUANTITY              PIC S9(9) COMP.
           05  AUDT-CARGO-CLASS           PIC X(4).
           05  AUDT-VESSEL-NAME           PIC X(40).
           05  AUDT-PRIORITY              PIC S9(9) COMP.
           05  AUDT-EFFECTIVE-DATE        PIC 9(8).
           05  AUDT-EFFECTIVE-DATE-R REDEFINES AUDT-EFFECTIVE-DATE.
               10  AUDT-YYYY  PIC 9(4).
               10  AUDT-MM    PIC 99.
               10  AUDT-DD    PIC 99.
           05  AUDT-CURRENCY-CODE         PIC X(3).
           05  AUDT-CREATED-TS            PIC X(26).
           05  AUDT-CANCELLED-FLAG        PIC X.
           05  AUDT-SURVEYOR-REF          PIC X(12).
           05  AUDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDT-VOYAGE-REF            PIC X(16).
           05  AUDT-FILLER          PIC X(24).
