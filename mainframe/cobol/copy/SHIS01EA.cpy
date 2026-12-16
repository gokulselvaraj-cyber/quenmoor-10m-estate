      * ==================================================================
      * COPYBOOK : SHIS01EA - APAC STORAGE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIS01EA.
           05  SHIS-REC-TYPE        PIC X(2).
           05  SHIS-SHIPMENT-NO           PIC X(12).
           05  SHIS-STORAGE-REF           PIC X(12).
           05  SHIS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIS-UPDATED-TS            PIC X(26).
           05  SHIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIS-TREATY-REF            PIC X(12).
           05  SHIS-CONTACT-EMAIL         PIC X(80).
           05  SHIS-INSURED-NAME          PIC X(60).
           05  SHIS-EFFECTIVE-DATE        PIC 9(8).
           05  SHIS-EFFECTIVE-DATE-R REDEFINES SHIS-EFFECTIVE-DATE.
               10  SHIS-YYYY  PIC 9(4).
               10  SHIS-MM    PIC 99.
               10  SHIS-DD    PIC 99.
           05  SHIS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIS-LIEN-FLAG             PIC X.
           05  SHIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIS-APPROVED-FLAG         PIC X.
           05  SHIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIS-FILLER          PIC X(26).
