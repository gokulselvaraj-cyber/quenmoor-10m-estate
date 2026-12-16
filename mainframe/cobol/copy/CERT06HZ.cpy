      * ==================================================================
      * COPYBOOK : CERT06HZ - AMER1TRANSIT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERT06HZ.
           05  CERT-REC-TYPE        PIC X(2).
           05  CERT-CERTIFICATE-NO        PIC X(12).
           05  CERT-TRANSIT-REF           PIC X(16).
           05  CERT-STATUS-CODE           PIC X(3).
           05  CERT-UPDATED-TS            PIC X(26).
           05  CERT-EFFECTIVE-DATE        PIC 9(8).
           05  CERT-EFFECTIVE-DATE-R REDEFINES CERT-EFFECTIVE-DATE.
               10  CERT-YYYY  PIC 9(4).
               10  CERT-MM    PIC 99.
               10  CERT-DD    PIC 99.
           05  CERT-PORT-OF-LOADING       PIC X(5).
           05  CERT-CREATED-BY            PIC X(12).
           05  CERT-CARGO-CLASS           PIC X(4).
           05  CERT-LINE-COUNT            PIC S9(9) COMP.
           05  CERT-INSURED-NAME          PIC X(60).
           05  CERT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERT-SURVEYOR-REF          PIC X(12).
           05  CERT-REMARKS               PIC X(120).
           05  CERT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERT-FILLER          PIC X(39).
