      * ==================================================================
      * COPYBOOK : SLIT04KT - LEVANT TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT04KT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(16).
           05  SLIT-STATUS-CODE           PIC X(3).
           05  SLIT-INSURED-NAME          PIC X(60).
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-CURRENCY-CODE         PIC X(3).
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIT-QUANTITY              PIC S9(9) COMP.
           05  SLIT-CARGO-CLASS           PIC X(4).
           05  SLIT-COUNTRY-CODE          PIC X(2).
           05  SLIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-APPROVED-FLAG         PIC X.
           05  SLIT-FILLER          PIC X(21).
