      * ==================================================================
      * COPYBOOK : POLS05QO - APAC1STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS05QO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(16).
           05  POLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-REMARKS               PIC X(120).
           05  POLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLS-EXPIRY-DATE           PIC 9(8).
           05  POLS-EXPIRY-DATE-R REDEFINES POLS-EXPIRY-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-BROKER-REF            PIC X(14).
           05  POLS-EFFECTIVE-DATE        PIC 9(8).
           05  POLS-EFFECTIVE-DATE-R REDEFINES POLS-EFFECTIVE-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-TREATY-REF            PIC X(12).
           05  POLS-STATUS-CODE           PIC X(3).
           05  POLS-CREATED-BY            PIC X(12).
           05  POLS-FILLER          PIC X(16).
