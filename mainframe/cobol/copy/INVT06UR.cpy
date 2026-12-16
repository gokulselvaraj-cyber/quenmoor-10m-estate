      * ==================================================================
      * COPYBOOK : INVT06UR - NORDIC1TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT06UR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(12).
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-CARGO-CLASS           PIC X(4).
           05  INVT-QUANTITY              PIC S9(9) COMP.
           05  INVT-COUNTRY-CODE          PIC X(2).
           05  INVT-CONTACT-EMAIL         PIC X(80).
           05  INVT-SETTLEMENT-DATE       PIC 9(8).
           05  INVT-SETTLEMENT-DATE-R REDEFINES INVT-SETTLEMENT-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-FILLER          PIC X(19).
