      * ==================================================================
      * COPYBOOK : SHIS01YA - AMER STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS01YA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(10).
           05  SHIS-CONTACT-EMAIL         PIC X(80).
           05  SHIS-CARGO-CLASS           PIC X(4).
           05  SHIS-LINE-COUNT            PIC S9(9) COMP.
           05  SHIS-LIEN-FLAG             PIC X.
           05  SHIS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIS-SURVEYOR-REF          PIC X(12).
           05  SHIS-STATUS-CODE           PIC X(3).
           05  SHIS-EXPIRY-DATE           PIC 9(8).
           05  SHIS-EXPIRY-DATE-R REDEFINES SHIS-EXPIRY-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-CREATED-TS            PIC X(26).
           05  SHIS-TREATY-REF            PIC X(12).
           05  SHIS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIS-SETTLEMENT-DATE       PIC 9(8).
           05  SHIS-SETTLEMENT-DATE-R REDEFINES SHIS-SETTLEMENT-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-FILLER          PIC X(26).
