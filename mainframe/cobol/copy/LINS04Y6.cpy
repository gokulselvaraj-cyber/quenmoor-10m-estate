      * ==================================================================
      * COPYBOOK : LINS04Y6 - LEVANT STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS04Y6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(12).
           05  LINS-APPROVED-FLAG         PIC X.
           05  LINS-CONTACT-EMAIL         PIC X(80).
           05  LINS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINS-CARGO-CLASS           PIC X(4).
           05  LINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINS-EFFECTIVE-DATE        PIC 9(8).
           05  LINS-EFFECTIVE-DATE-R REDEFINES LINS-EFFECTIVE-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-FILLER          PIC X(22).
