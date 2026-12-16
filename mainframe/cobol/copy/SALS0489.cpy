      * ==================================================================
      * COPYBOOK : SALS0489 - BALTIC STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS0489.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(12).
           05  SALS-REMARKS               PIC X(120).
           05  SALS-BROKER-REF            PIC X(14).
           05  SALS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALS-TREATY-REF            PIC X(12).
           05  SALS-CONTACT-EMAIL         PIC X(80).
           05  SALS-PORT-OF-DISCHARGE     PIC X(5).
           05  SALS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-QUANTITY              PIC S9(9) COMP.
           05  SALS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-UPDATED-TS            PIC X(26).
           05  SALS-CURRENCY-CODE         PIC X(3).
           05  SALS-FILLER          PIC X(25).
