      * ==================================================================
      * COPYBOOK : LEDT05AP - EMEA1TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT05AP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(10).
           05  LEDT-VESSEL-NAME           PIC X(40).
           05  LEDT-CANCELLED-FLAG        PIC X.
           05  LEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDT-APPROVED-FLAG         PIC X.
           05  LEDT-CREATED-TS            PIC X(26).
           05  LEDT-COUNTRY-CODE          PIC X(2).
           05  LEDT-STATUS-CODE           PIC X(3).
           05  LEDT-BROKER-REF            PIC X(14).
           05  LEDT-QUANTITY              PIC S9(9) COMP.
           05  LEDT-TREATY-REF            PIC X(12).
           05  LEDT-PERIL-CODE            PIC X(4).
           05  LEDT-FILLER          PIC X(17).
