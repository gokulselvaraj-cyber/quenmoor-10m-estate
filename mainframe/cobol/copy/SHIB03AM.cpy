      * ==================================================================
      * COPYBOOK : SHIB03AM - IBERIA BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB03AM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(10).
           05  SHIB-CARGO-CLASS           PIC X(4).
           05  SHIB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-APPROVED-FLAG         PIC X.
           05  SHIB-STATUS-CODE           PIC X(3).
           05  SHIB-PORT-OF-LOADING       PIC X(5).
           05  SHIB-COUNTRY-CODE          PIC X(2).
           05  SHIB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIB-QUANTITY              PIC S9(9) COMP.
           05  SHIB-SURVEYOR-REF          PIC X(12).
           05  SHIB-TREATY-REF            PIC X(12).
           05  SHIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIB-EFFECTIVE-DATE        PIC 9(8).
           05  SHIB-EFFECTIVE-DATE-R REDEFINES SHIB-EFFECTIVE-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-FILLER          PIC X(38).
