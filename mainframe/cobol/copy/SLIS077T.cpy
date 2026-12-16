      * ==================================================================
      * COPYBOOK : SLIS077T - NORDIC1STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS077T.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(12).
           05  SLIS-CREATED-TS            PIC X(26).
           05  SLIS-VESSEL-NAME           PIC X(40).
           05  SLIS-PRIORITY              PIC S9(9) COMP.
           05  SLIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-CONTACT-EMAIL         PIC X(80).
           05  SLIS-STATUS-CODE           PIC X(3).
           05  SLIS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIS-REMARKS               PIC X(120).
           05  SLIS-EXPIRY-DATE           PIC 9(8).
           05  SLIS-EXPIRY-DATE-R REDEFINES SLIS-EXPIRY-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-FILLER          PIC X(33).
