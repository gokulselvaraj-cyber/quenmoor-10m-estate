      * ==================================================================
      * COPYBOOK : INVT056R - EMEA1TRANSIT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVT056R.
           05  INVT-REC-TYPE        PIC X(2).
           05  INVT-INVOICE-NO            PIC X(12).
           05  INVT-TRANSIT-REF           PIC X(16).
           05  INVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVT-PORT-OF-DISCHARGE     PIC X(5).
           05  INVT-PERIL-CODE            PIC X(4).
           05  INVT-LIEN-FLAG             PIC X.
           05  INVT-PORT-OF-LOADING       PIC X(5).
           05  INVT-CANCELLED-FLAG        PIC X.
           05  INVT-PRIORITY              PIC S9(9) COMP.
           05  INVT-CONTACT-EMAIL         PIC X(80).
           05  INVT-LINE-COUNT            PIC S9(9) COMP.
           05  INVT-FILLER          PIC X(19).
