      * ==================================================================
      * COPYBOOK : CONO06QM - NORDIC1OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO06QM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(10).
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-VESSEL-NAME           PIC X(40).
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CREATED-BY            PIC X(12).
           05  CONO-SETTLEMENT-DATE       PIC 9(8).
           05  CONO-SETTLEMENT-DATE-R REDEFINES CONO-SETTLEMENT-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-FILLER          PIC X(38).
