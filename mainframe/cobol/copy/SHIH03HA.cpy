      * ==================================================================
      * COPYBOOK : SHIH03HA - GULF HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH03HA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(16).
           05  SHIH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIH-EFFECTIVE-DATE        PIC 9(8).
           05  SHIH-EFFECTIVE-DATE-R REDEFINES SHIH-EFFECTIVE-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-UPDATED-TS            PIC X(26).
           05  SHIH-CONTACT-EMAIL         PIC X(80).
           05  SHIH-CREATED-BY            PIC X(12).
           05  SHIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIH-STATUS-CODE           PIC X(3).
           05  SHIH-QUANTITY              PIC S9(9) COMP.
           05  SHIH-REMARKS               PIC X(120).
           05  SHIH-INSURED-NAME          PIC X(60).
           05  SHIH-FILLER          PIC X(38).
