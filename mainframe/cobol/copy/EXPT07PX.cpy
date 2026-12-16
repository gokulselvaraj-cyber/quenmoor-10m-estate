      * ==================================================================
      * COPYBOOK : EXPT07PX - IBERIA1TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT07PX.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(16).
           05  EXPT-VESSEL-NAME           PIC X(40).
           05  EXPT-EXPIRY-DATE           PIC 9(8).
           05  EXPT-EXPIRY-DATE-R REDEFINES EXPT-EXPIRY-DATE.
               10  EXPT-YYYY  PIC 9(4).
               10  EXPT-MM    PIC 99.
               10  EXPT-DD    PIC 99.
           05  EXPT-CANCELLED-FLAG        PIC X.
           05  EXPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-CREATED-BY            PIC X(12).
           05  EXPT-APPROVED-FLAG         PIC X.
           05  EXPT-SURVEYOR-REF          PIC X(12).
           05  EXPT-QUANTITY              PIC S9(9) COMP.
           05  EXPT-PRIORITY              PIC S9(9) COMP.
           05  EXPT-VOYAGE-REF            PIC X(16).
           05  EXPT-FILLER          PIC X(37).
