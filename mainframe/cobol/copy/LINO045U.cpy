      * ==================================================================
      * COPYBOOK : LINO045U - BALTIC OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO045U.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(12).
           05  LINO-CREATED-TS            PIC X(26).
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINO-EXPIRY-DATE           PIC 9(8).
           05  LINO-EXPIRY-DATE-R REDEFINES LINO-EXPIRY-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-VESSEL-NAME           PIC X(40).
           05  LINO-CONTACT-EMAIL         PIC X(80).
           05  LINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINO-PERIL-CODE            PIC X(4).
           05  LINO-REMARKS               PIC X(120).
           05  LINO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINO-SURVEYOR-REF          PIC X(12).
           05  LINO-EFFECTIVE-DATE        PIC 9(8).
           05  LINO-EFFECTIVE-DATE-R REDEFINES LINO-EFFECTIVE-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-FILLER          PIC X(34).
