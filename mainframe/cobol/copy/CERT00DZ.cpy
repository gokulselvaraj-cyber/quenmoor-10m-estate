      * ==================================================================
      * COPYBOOK : CERT00DZ - TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT00DZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(16).
           05  CERT-STATUS-CODE           PIC X(3).
           05  CERT-COUNTRY-CODE          PIC X(2).
           05  CERT-SURVEYOR-REF          PIC X(12).
           05  CERT-CURRENCY-CODE         PIC X(3).
           05  CERT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-TREATY-REF            PIC X(12).
           05  CERT-CONTACT-EMAIL         PIC X(80).
           05  CERT-VOYAGE-REF            PIC X(16).
           05  CERT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERT-CANCELLED-FLAG        PIC X.
           05  CERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERT-FILLER          PIC X(39).
