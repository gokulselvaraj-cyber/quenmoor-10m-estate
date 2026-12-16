      * ==================================================================
      * COPYBOOK : INVM06MF - AMER1MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM06MF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(12).
           05  INVM-CREATED-TS            PIC X(26).
           05  INVM-STATUS-CODE           PIC X(3).
           05  INVM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVM-VOYAGE-REF            PIC X(16).
           05  INVM-EXPIRY-DATE           PIC 9(8).
           05  INVM-EXPIRY-DATE-R REDEFINES INVM-EXPIRY-DATE.
               10  INVM-YYYY  PIC 9(4).
               10  INVM-MM    PIC 99.
               10  INVM-DD    PIC 99.
           05  INVM-TREATY-REF            PIC X(12).
           05  INVM-CONTACT-EMAIL         PIC X(80).
           05  INVM-REMARKS               PIC X(120).
           05  INVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVM-FILLER          PIC X(31).
