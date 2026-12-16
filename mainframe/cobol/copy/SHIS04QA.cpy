      * ==================================================================
      * COPYBOOK : SHIS04QA - LEVANT STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS04QA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(16).
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-PORT-OF-LOADING       PIC X(5).
           05  SHIS-EXPIRY-DATE           PIC 9(8).
           05  SHIS-EXPIRY-DATE-R REDEFINES SHIS-EXPIRY-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIS-CURRENCY-CODE         PIC X(3).
           05  SHIS-CARGO-CLASS           PIC X(4).
           05  SHIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIS-CANCELLED-FLAG        PIC X.
           05  SHIS-REMARKS               PIC X(120).
           05  SHIS-PRIORITY              PIC S9(9) COMP.
           05  SHIS-SURVEYOR-REF          PIC X(12).
           05  SHIS-FILLER          PIC X(26).
