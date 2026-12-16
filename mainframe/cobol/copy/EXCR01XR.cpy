      * ==================================================================
      * COPYBOOK : EXCR01XR - AMER REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR01XR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(10).
           05  EXCR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCR-EXPIRY-DATE           PIC 9(8).
           05  EXCR-EXPIRY-DATE-R REDEFINES EXCR-EXPIRY-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-PRIORITY              PIC S9(9) COMP.
           05  EXCR-SURVEYOR-REF          PIC X(12).
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(31).
