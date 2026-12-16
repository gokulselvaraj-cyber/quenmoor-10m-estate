      * ==================================================================
      * COPYBOOK : CONO077O - NORDIC1OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO077O.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(10).
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-PERIL-CODE            PIC X(4).
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-REMARKS               PIC X(120).
           05  CONO-VESSEL-NAME           PIC X(40).
           05  CONO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONO-SURVEYOR-REF          PIC X(12).
           05  CONO-LINE-COUNT            PIC S9(9) COMP.
           05  CONO-FILLER          PIC X(28).
