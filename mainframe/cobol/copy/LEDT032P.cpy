      * ==================================================================
      * COPYBOOK : LEDT032P - IBERIA TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT032P.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(10).
           05  LEDT-CREATED-BY            PIC X(12).
           05  LEDT-EXPIRY-DATE           PIC 9(8).
           05  LEDT-EXPIRY-DATE-R REDEFINES LEDT-EXPIRY-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDT-STATUS-CODE           PIC X(3).
           05  LEDT-PRIORITY              PIC S9(9) COMP.
           05  LEDT-INSURED-NAME          PIC X(60).
           05  LEDT-BROKER-REF            PIC X(14).
           05  LEDT-FILLER          PIC X(17).
