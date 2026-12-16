      * ==================================================================
      * COPYBOOK : CERS03KZ - GULF STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS03KZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(16).
           05  CERS-CANCELLED-FLAG        PIC X.
           05  CERS-CREATED-BY            PIC X(12).
           05  CERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERS-VESSEL-NAME           PIC X(40).
           05  CERS-SURVEYOR-REF          PIC X(12).
           05  CERS-PRIORITY              PIC S9(9) COMP.
           05  CERS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERS-SETTLEMENT-DATE       PIC 9(8).
           05  CERS-SETTLEMENT-DATE-R REDEFINES CERS-SETTLEMENT-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-FILLER          PIC X(27).
