      * ==================================================================
      * COPYBOOK : INVT02YR - IBERIA TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT02YR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(12).
           05  INVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVT-VESSEL-NAME           PIC X(40).
           05  INVT-CANCELLED-FLAG        PIC X.
           05  INVT-PRIORITY              PIC S9(9) COMP.
           05  INVT-STATUS-CODE           PIC X(3).
           05  INVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVT-PORT-OF-DISCHARGE     PIC X(5).
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-CREATED-BY            PIC X(12).
           05  INVT-VOYAGE-REF            PIC X(16).
           05  INVT-SETTLEMENT-DATE       PIC 9(8).
           05  INVT-SETTLEMENT-DATE-R REDEFINES INVT-SETTLEMENT-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVT-FILLER          PIC X(19).
