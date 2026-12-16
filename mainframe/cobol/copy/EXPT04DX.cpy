      * ==================================================================
      * COPYBOOK : EXPT04DX - BALTIC TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT04DX.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(12).
           05  EXPT-UPDATED-TS            PIC X(26).
           05  EXPT-PERIL-CODE            PIC X(4).
           05  EXPT-LINE-COUNT            PIC S9(9) COMP.
           05  EXPT-APPROVED-FLAG         PIC X.
           05  EXPT-VOYAGE-REF            PIC X(16).
           05  EXPT-SURVEYOR-REF          PIC X(12).
           05  EXPT-COUNTRY-CODE          PIC X(2).
           05  EXPT-REMARKS               PIC X(120).
           05  EXPT-CONTACT-EMAIL         PIC X(80).
           05  EXPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPT-CURRENCY-CODE         PIC X(3).
           05  EXPT-FILLER          PIC X(37).
