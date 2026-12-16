      * ==================================================================
      * COPYBOOK : PERT04GV - LEVANT TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT04GV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(10).
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-COUNTRY-CODE          PIC X(2).
           05  PERT-PRIORITY              PIC S9(9) COMP.
           05  PERT-CONTACT-EMAIL         PIC X(80).
           05  PERT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERT-LINE-COUNT            PIC S9(9) COMP.
           05  PERT-CREATED-BY            PIC X(12).
           05  PERT-EXPIRY-DATE           PIC 9(8).
           05  PERT-EXPIRY-DATE-R REDEFINES PERT-EXPIRY-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-UPDATED-TS            PIC X(26).
           05  PERT-FILLER          PIC X(23).
