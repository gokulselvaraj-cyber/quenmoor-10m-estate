      * ==================================================================
      * COPYBOOK : POLS03IO - GULF STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS03IO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(12).
           05  POLS-CURRENCY-CODE         PIC X(3).
           05  POLS-TREATY-REF            PIC X(12).
           05  POLS-PRIORITY              PIC S9(9) COMP.
           05  POLS-SETTLEMENT-DATE       PIC 9(8).
           05  POLS-SETTLEMENT-DATE-R REDEFINES POLS-SETTLEMENT-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-QUANTITY              PIC S9(9) COMP.
           05  POLS-CANCELLED-FLAG        PIC X.
           05  POLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-APPROVED-FLAG         PIC X.
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-EFFECTIVE-DATE        PIC 9(8).
           05  POLS-EFFECTIVE-DATE-R REDEFINES POLS-EFFECTIVE-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLS-VOYAGE-REF            PIC X(16).
           05  POLS-FILLER          PIC X(16).
