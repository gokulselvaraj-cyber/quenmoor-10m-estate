      * ==================================================================
      * COPYBOOK : DEDT03C7 - GULF TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT03C7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(10).
           05  DEDT-APPROVED-FLAG         PIC X.
           05  DEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-CREATED-TS            PIC X(26).
           05  DEDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDT-EXPIRY-DATE           PIC 9(8).
           05  DEDT-EXPIRY-DATE-R REDEFINES DEDT-EXPIRY-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-PERIL-CODE            PIC X(4).
           05  DEDT-STATUS-CODE           PIC X(3).
           05  DEDT-BROKER-REF            PIC X(14).
           05  DEDT-LINE-COUNT            PIC S9(9) COMP.
           05  DEDT-CONTACT-EMAIL         PIC X(80).
           05  DEDT-TREATY-REF            PIC X(12).
           05  DEDT-FILLER          PIC X(23).
