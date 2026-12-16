      * ==================================================================
      * COPYBOOK : INCS03I1 - GULF STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS03I1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(16).
           05  INCS-VESSEL-NAME           PIC X(40).
           05  INCS-CONTACT-EMAIL         PIC X(80).
           05  INCS-LINE-COUNT            PIC S9(9) COMP.
           05  INCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCS-STATUS-CODE           PIC X(3).
           05  INCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-PERIL-CODE            PIC X(4).
           05  INCS-COUNTRY-CODE          PIC X(2).
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCS-EXPIRY-DATE           PIC 9(8).
           05  INCS-EXPIRY-DATE-R REDEFINES INCS-EXPIRY-DATE.
               10  INCS-YYYY  PIC 9(4).
               10  INCS-MM    PIC 99.
               10  INCS-DD    PIC 99.
           05  INCS-CREATED-BY            PIC X(12).
           05  INCS-FILLER          PIC X(17).
