      * ==================================================================
      * COPYBOOK : MANT035N - IBERIA TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT035N.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANT-CARGO-CLASS           PIC X(4).
           05  MANT-EFFECTIVE-DATE        PIC 9(8).
           05  MANT-EFFECTIVE-DATE-R REDEFINES MANT-EFFECTIVE-DATE.
               10  MANT-YYYY  PIC 9(4).
               10  MANT-MM    PIC 99.
               10  MANT-DD    PIC 99.
           05  MANT-CONTACT-EMAIL         PIC X(80).
           05  MANT-PRIORITY              PIC S9(9) COMP.
           05  MANT-EXPIRY-DATE           PIC 9(8).
           05  MANT-EXPIRY-DATE-R REDEFINES MANT-EXPIRY-DATE.
               10  MANT-YYYY  PIC 9(4).
               10  MANT-MM    PIC 99.
               10  MANT-DD    PIC 99.
           05  MANT-STATUS-CODE           PIC X(3).
           05  MANT-BROKER-REF            PIC X(14).
           05  MANT-FILLER          PIC X(27).
