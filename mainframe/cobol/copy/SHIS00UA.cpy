      * ==================================================================
      * COPYBOOK : SHIS00UA - EMEA STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS00UA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIS-SETTLEMENT-DATE       PIC 9(8).
           05  SHIS-SETTLEMENT-DATE-R REDEFINES SHIS-SETTLEMENT-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-SURVEYOR-REF          PIC X(12).
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIS-VOYAGE-REF            PIC X(16).
           05  SHIS-EFFECTIVE-DATE        PIC 9(8).
           05  SHIS-EFFECTIVE-DATE-R REDEFINES SHIS-EFFECTIVE-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-FILLER          PIC X(26).
