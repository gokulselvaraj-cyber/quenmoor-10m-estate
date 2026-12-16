      * ==================================================================
      * COPYBOOK : POLP02GC - NORDIC PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP02GC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(16).
           05  POLP-PRIORITY              PIC S9(9) COMP.
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-PERIL-CODE            PIC X(4).
           05  POLP-QUANTITY              PIC S9(9) COMP.
           05  POLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLP-COUNTRY-CODE          PIC X(2).
           05  POLP-REMARKS               PIC X(120).
           05  POLP-SETTLEMENT-DATE       PIC 9(8).
           05  POLP-SETTLEMENT-DATE-R REDEFINES POLP-SETTLEMENT-DATE.
               10  POLP-YYYY  PIC 9(4).
               10  POLP-MM    PIC 99.
               10  POLP-DD    PIC 99.
           05  POLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-SURVEYOR-REF          PIC X(12).
           05  POLP-PORT-OF-LOADING       PIC X(5).
           05  POLP-FILLER          PIC X(28).
