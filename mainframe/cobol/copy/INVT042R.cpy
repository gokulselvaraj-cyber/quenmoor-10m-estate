      * ==================================================================
      * COPYBOOK : INVT042R - BALTIC TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT042R.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(16).
           05  INVT-CREATED-TS            PIC X(26).
           05  INVT-VESSEL-NAME           PIC X(40).
           05  INVT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVT-QUANTITY              PIC S9(9) COMP.
           05  INVT-EXPIRY-DATE           PIC 9(8).
           05  INVT-EXPIRY-DATE-R REDEFINES INVT-EXPIRY-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-CONTACT-EMAIL         PIC X(80).
           05  INVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVT-EFFECTIVE-DATE        PIC 9(8).
           05  INVT-EFFECTIVE-DATE-R REDEFINES INVT-EFFECTIVE-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-TREATY-REF            PIC X(12).
           05  INVT-REMARKS               PIC X(120).
           05  INVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVT-FILLER          PIC X(19).
