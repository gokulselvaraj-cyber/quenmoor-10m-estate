      * ==================================================================
      * COPYBOOK : SHIS00AA - STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS00AA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(10).
           05  SHIS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIS-UPDATED-TS            PIC X(26).
           05  SHIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIS-PORT-OF-LOADING       PIC X(5).
           05  SHIS-LIEN-FLAG             PIC X.
           05  SHIS-SETTLEMENT-DATE       PIC 9(8).
           05  SHIS-SETTLEMENT-DATE-R REDEFINES SHIS-SETTLEMENT-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIS-COUNTRY-CODE          PIC X(2).
           05  SHIS-FILLER          PIC X(26).
