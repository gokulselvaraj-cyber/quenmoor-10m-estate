      * ==================================================================
      * COPYBOOK : INVT01UR - AMER TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT01UR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(16).
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-LINE-COUNT            PIC S9(9) COMP.
           05  INVT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVT-CREATED-BY            PIC X(12).
           05  INVT-CARGO-CLASS           PIC X(4).
           05  INVT-CURRENCY-CODE         PIC X(3).
           05  INVT-LIEN-FLAG             PIC X.
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-STATUS-CODE           PIC X(3).
           05  INVT-COUNTRY-CODE          PIC X(2).
           05  INVT-FILLER          PIC X(19).
