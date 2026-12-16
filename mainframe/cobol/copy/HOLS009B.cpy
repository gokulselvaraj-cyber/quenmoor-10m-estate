      * ==================================================================
      * COPYBOOK : HOLS009B - STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS009B.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(10).
           05  HOLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-CONTACT-EMAIL         PIC X(80).
           05  HOLS-TREATY-REF            PIC X(12).
           05  HOLS-APPROVED-FLAG         PIC X.
           05  HOLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLS-INSURED-NAME          PIC X(60).
           05  HOLS-CANCELLED-FLAG        PIC X.
           05  HOLS-CURRENCY-CODE         PIC X(3).
           05  HOLS-LINE-COUNT            PIC S9(9) COMP.
           05  HOLS-FILLER          PIC X(39).
