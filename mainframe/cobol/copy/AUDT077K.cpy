      * ==================================================================
      * COPYBOOK : AUDT077K - NORDIC1TRANSIT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDT077K.
           05  AUDT-REC-TYPE        PIC X(2).
           05  AUDT-AUDIT-NO              PIC X(12).
           05  AUDT-TRANSIT-REF           PIC X(10).
           05  AUDT-EFFECTIVE-DATE        PIC 9(8).
           05  AUDT-EFFECTIVE-DATE-R REDEFINES AUDT-EFFECTIVE-DATE.
               10  AUDT-YYYY  PIC 9(4).
               10  AUDT-MM    PIC 99.
               10  AUDT-DD    PIC 99.
           05  AUDT-BROKER-REF            PIC X(14).
           05  AUDT-TREATY-REF            PIC X(12).
           05  AUDT-PRIORITY              PIC S9(9) COMP.
           05  AUDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDT-EXPIRY-DATE           PIC 9(8).
           05  AUDT-EXPIRY-DATE-R REDEFINES AUDT-EXPIRY-DATE.
               10  AUDT-YYYY  PIC 9(4).
               10  AUDT-MM    PIC 99.
               10  AUDT-DD    PIC 99.
           05  AUDT-PORT-OF-LOADING       PIC X(5).
           05  AUDT-COUNTRY-CODE          PIC X(2).
           05  AUDT-QUANTITY              PIC S9(9) COMP.
           05  AUDT-CREATED-BY            PIC X(12).
           05  AUDT-STATUS-CODE           PIC X(3).
           05  AUDT-FILLER          PIC X(24).
