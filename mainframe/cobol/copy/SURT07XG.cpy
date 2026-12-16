      * ==================================================================
      * COPYBOOK : SURT07XG - GULF1TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT07XG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(10).
           05  SURT-EXPIRY-DATE           PIC 9(8).
           05  SURT-EXPIRY-DATE-R REDEFINES SURT-EXPIRY-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-REMARKS               PIC X(120).
           05  SURT-CONTACT-EMAIL         PIC X(80).
           05  SURT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURT-CARGO-CLASS           PIC X(4).
           05  SURT-STATUS-CODE           PIC X(3).
           05  SURT-SURVEYOR-REF          PIC X(12).
           05  SURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURT-PRIORITY              PIC S9(9) COMP.
           05  SURT-FILLER          PIC X(20).
