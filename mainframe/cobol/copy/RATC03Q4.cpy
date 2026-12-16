      * ==================================================================
      * COPYBOOK : RATC03Q4 - GULF CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC03Q4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(12).
           05  RATC-STATUS-CODE           PIC X(3).
           05  RATC-QUANTITY              PIC S9(9) COMP.
           05  RATC-INSURED-NAME          PIC X(60).
           05  RATC-CREATED-BY            PIC X(12).
           05  RATC-CONTACT-EMAIL         PIC X(80).
           05  RATC-EXPIRY-DATE           PIC 9(8).
           05  RATC-EXPIRY-DATE-R REDEFINES RATC-EXPIRY-DATE.
               10  RATC-YYYY  PIC 9(4).
               10  RATC-MM    PIC 99.
               10  RATC-DD    PIC 99.
           05  RATC-SURVEYOR-REF          PIC X(12).
           05  RATC-FILLER          PIC X(20).
