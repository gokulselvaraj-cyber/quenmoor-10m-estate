      * ==================================================================
      * COPYBOOK : SHIL05XM - APAC1LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL05XM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(10).
           05  SHIL-LIEN-FLAG             PIC X.
           05  SHIL-REMARKS               PIC X(120).
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-EXPIRY-DATE           PIC 9(8).
           05  SHIL-EXPIRY-DATE-R REDEFINES SHIL-EXPIRY-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-INSURED-NAME          PIC X(60).
           05  SHIL-CONTACT-EMAIL         PIC X(80).
           05  SHIL-APPROVED-FLAG         PIC X.
           05  SHIL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIL-TREATY-REF            PIC X(12).
           05  SHIL-COUNTRY-CODE          PIC X(2).
           05  SHIL-FILLER          PIC X(26).
