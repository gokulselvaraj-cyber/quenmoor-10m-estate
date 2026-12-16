      * ==================================================================
      * COPYBOOK : AUDT06NK - AMER1TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT06NK.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(16).
           05  AUDT-INSURED-NAME          PIC X(60).
           05  AUDT-STATUS-CODE           PIC X(3).
           05  AUDT-APPROVED-FLAG         PIC X.
           05  AUDT-PORT-OF-LOADING       PIC X(5).
           05  AUDT-EXPIRY-DATE           PIC 9(8).
           05  AUDT-EXPIRY-DATE-R REDEFINES AUDT-EXPIRY-DATE.
               10  AUDT-YYYY  PIC 9(4).
               10  AUDT-MM    PIC 99.
               10  AUDT-DD    PIC 99.
           05  AUDT-CARGO-CLASS           PIC X(4).
           05  AUDT-VOYAGE-REF            PIC X(16).
           05  AUDT-QUANTITY              PIC S9(9) COMP.
           05  AUDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDT-SURVEYOR-REF          PIC X(12).
           05  AUDT-CANCELLED-FLAG        PIC X.
           05  AUDT-FILLER          PIC X(24).
