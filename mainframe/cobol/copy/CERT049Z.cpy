      * ==================================================================
      * COPYBOOK : CERT049Z - BALTIC TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT049Z.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(10).
           05  CERT-PORT-OF-LOADING       PIC X(5).
           05  CERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERT-CONTACT-EMAIL         PIC X(80).
           05  CERT-UPDATED-TS            PIC X(26).
           05  CERT-TREATY-REF            PIC X(12).
           05  CERT-FILLER          PIC X(39).
