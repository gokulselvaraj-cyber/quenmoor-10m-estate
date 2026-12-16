      * ==================================================================
      * COPYBOOK : COMS04X6 - LEVANT STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS04X6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(16).
           05  COMS-PRIORITY              PIC S9(9) COMP.
           05  COMS-SETTLEMENT-DATE       PIC 9(8).
           05  COMS-SETTLEMENT-DATE-R REDEFINES COMS-SETTLEMENT-DATE.
               10  COMS-YYYY  PIC 9(4).
               10  COMS-MM    PIC 99.
               10  COMS-DD    PIC 99.
           05  COMS-VOYAGE-REF            PIC X(16).
           05  COMS-CREATED-BY            PIC X(12).
           05  COMS-REMARKS               PIC X(120).
           05  COMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMS-INSURED-NAME          PIC X(60).
           05  COMS-EXPIRY-DATE           PIC 9(8).
           05  COMS-EXPIRY-DATE-R REDEFINES COMS-EXPIRY-DATE.
               10  COMS-YYYY  PIC 9(4).
               10  COMS-MM    PIC 99.
               10  COMS-DD    PIC 99.
           05  COMS-CONTACT-EMAIL         PIC X(80).
           05  COMS-FILLER          PIC X(34).
