      * ==================================================================
      * COPYBOOK : INVT07YR - GULF1TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT07YR.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(12).
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-LIEN-FLAG             PIC X.
           05  INVT-CONTACT-EMAIL         PIC X(80).
           05  INVT-EXPIRY-DATE           PIC 9(8).
           05  INVT-EXPIRY-DATE-R REDEFINES INVT-EXPIRY-DATE.
               10  INVT-YYYY  PIC 9(4).
               10  INVT-MM    PIC 99.
               10  INVT-DD    PIC 99.
           05  INVT-REMARKS               PIC X(120).
           05  INVT-STATUS-CODE           PIC X(3).
           05  INVT-VESSEL-NAME           PIC X(40).
           05  INVT-TREATY-REF            PIC X(12).
           05  INVT-CREATED-BY            PIC X(12).
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVT-FILLER          PIC X(19).
