      * ==================================================================
      * COPYBOOK : RENS07RH - IBERIA1STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS07RH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(12).
           05  RENS-EFFECTIVE-DATE        PIC 9(8).
           05  RENS-EFFECTIVE-DATE-R REDEFINES RENS-EFFECTIVE-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-CANCELLED-FLAG        PIC X.
           05  RENS-APPROVED-FLAG         PIC X.
           05  RENS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENS-CARGO-CLASS           PIC X(4).
           05  RENS-QUANTITY              PIC S9(9) COMP.
           05  RENS-SURVEYOR-REF          PIC X(12).
           05  RENS-STATUS-CODE           PIC X(3).
           05  RENS-CONTACT-EMAIL         PIC X(80).
           05  RENS-FILLER          PIC X(21).
