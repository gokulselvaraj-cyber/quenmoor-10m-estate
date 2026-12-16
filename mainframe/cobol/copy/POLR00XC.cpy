      * ==================================================================
      * COPYBOOK : POLR00XC - EMEA REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR00XC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(10).
           05  POLR-STATUS-CODE           PIC X(3).
           05  POLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLR-BROKER-REF            PIC X(14).
           05  POLR-INSURED-NAME          PIC X(60).
           05  POLR-SURVEYOR-REF          PIC X(12).
           05  POLR-CONTACT-EMAIL         PIC X(80).
           05  POLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLR-EXPIRY-DATE           PIC 9(8).
           05  POLR-EXPIRY-DATE-R REDEFINES POLR-EXPIRY-DATE.
               10  POLR-YYYY  PIC 9(4).
               10  POLR-MM    PIC 99.
               10  POLR-DD    PIC 99.
           05  POLR-REMARKS               PIC X(120).
           05  POLR-CARGO-CLASS           PIC X(4).
           05  POLR-FILLER          PIC X(16).
