      * ==================================================================
      * COPYBOOK : SLIT07CT - IBERIA1TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT07CT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(10).
           05  SLIT-VESSEL-NAME           PIC X(40).
           05  SLIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-SETTLEMENT-DATE       PIC 9(8).
           05  SLIT-SETTLEMENT-DATE-R REDEFINES SLIT-SETTLEMENT-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-QUANTITY              PIC S9(9) COMP.
           05  SLIT-PERIL-CODE            PIC X(4).
           05  SLIT-CURRENCY-CODE         PIC X(3).
           05  SLIT-LIEN-FLAG             PIC X.
           05  SLIT-FILLER          PIC X(21).
