      * ==================================================================
      * COPYBOOK : MANP02IB - NORDIC PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP02IB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(12).
           05  MANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANP-APPROVED-FLAG         PIC X.
           05  MANP-QUANTITY              PIC S9(9) COMP.
           05  MANP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANP-TREATY-REF            PIC X(12).
           05  MANP-EFFECTIVE-DATE        PIC 9(8).
           05  MANP-EFFECTIVE-DATE-R REDEFINES MANP-EFFECTIVE-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-CANCELLED-FLAG        PIC X.
           05  MANP-UPDATED-TS            PIC X(26).
           05  MANP-INSURED-NAME          PIC X(60).
           05  MANP-LIEN-FLAG             PIC X.
           05  MANP-SURVEYOR-REF          PIC X(12).
           05  MANP-FILLER          PIC X(27).
