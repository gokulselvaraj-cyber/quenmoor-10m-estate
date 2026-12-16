      * ==================================================================
      * COPYBOOK : CERT03PZ - GULF TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT03PZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(10).
           05  CERT-EXPIRY-DATE           PIC 9(8).
           05  CERT-EXPIRY-DATE-R REDEFINES CERT-EXPIRY-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-TREATY-REF            PIC X(12).
           05  CERT-QUANTITY              PIC S9(9) COMP.
           05  CERT-EFFECTIVE-DATE        PIC 9(8).
           05  CERT-EFFECTIVE-DATE-R REDEFINES CERT-EFFECTIVE-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERT-LINE-COUNT            PIC S9(9) COMP.
           05  CERT-SURVEYOR-REF          PIC X(12).
           05  CERT-REMARKS               PIC X(120).
           05  CERT-FILLER          PIC X(39).
