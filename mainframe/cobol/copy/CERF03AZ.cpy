      * ==================================================================
      * COPYBOOK : CERF03AZ - IBERIA FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF03AZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(16).
           05  CERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERF-LIEN-FLAG             PIC X.
           05  CERF-CURRENCY-CODE         PIC X(3).
           05  CERF-STATUS-CODE           PIC X(3).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-CREATED-TS            PIC X(26).
           05  CERF-EXPIRY-DATE           PIC 9(8).
           05  CERF-EXPIRY-DATE-R REDEFINES CERF-EXPIRY-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-VOYAGE-REF            PIC X(16).
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-PRIORITY              PIC S9(9) COMP.
           05  CERF-REMARKS               PIC X(120).
           05  CERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERF-FILLER          PIC X(27).
