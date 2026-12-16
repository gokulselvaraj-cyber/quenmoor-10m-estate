      * ==================================================================
      * COPYBOOK : SHIH02DA - NORDIC HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH02DA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(12).
           05  SHIH-LINE-COUNT            PIC S9(9) COMP.
           05  SHIH-TREATY-REF            PIC X(12).
           05  SHIH-COUNTRY-CODE          PIC X(2).
           05  SHIH-REMARKS               PIC X(120).
           05  SHIH-PERIL-CODE            PIC X(4).
           05  SHIH-PRIORITY              PIC S9(9) COMP.
           05  SHIH-EFFECTIVE-DATE        PIC 9(8).
           05  SHIH-EFFECTIVE-DATE-R REDEFINES SHIH-EFFECTIVE-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-CARGO-CLASS           PIC X(4).
           05  SHIH-FILLER          PIC X(38).
