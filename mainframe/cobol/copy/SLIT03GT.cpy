      * ==================================================================
      * COPYBOOK : SLIT03GT - GULF TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT03GT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-CURRENCY-CODE         PIC X(3).
           05  SLIT-EXPIRY-DATE           PIC 9(8).
           05  SLIT-EXPIRY-DATE-R REDEFINES SLIT-EXPIRY-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-COUNTRY-CODE          PIC X(2).
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-APPROVED-FLAG         PIC X.
           05  SLIT-CREATED-TS            PIC X(26).
           05  SLIT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-FILLER          PIC X(21).
