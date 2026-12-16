      * ==================================================================
      * COPYBOOK : CERT021Z - AMER TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT021Z.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(12).
           05  CERT-TREATY-REF            PIC X(12).
           05  CERT-LIEN-FLAG             PIC X.
           05  CERT-EFFECTIVE-DATE        PIC 9(8).
           05  CERT-EFFECTIVE-DATE-R REDEFINES CERT-EFFECTIVE-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-SURVEYOR-REF          PIC X(12).
           05  CERT-PORT-OF-LOADING       PIC X(5).
           05  CERT-INSURED-NAME          PIC X(60).
           05  CERT-QUANTITY              PIC S9(9) COMP.
           05  CERT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-FILLER          PIC X(39).
