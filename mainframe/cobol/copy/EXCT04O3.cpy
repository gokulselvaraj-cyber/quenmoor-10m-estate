      * ==================================================================
      * COPYBOOK : EXCT04O3 - LEVANT TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT04O3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-UPDATED-TS            PIC X(26).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-REMARKS               PIC X(120).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-FILLER          PIC X(19).
