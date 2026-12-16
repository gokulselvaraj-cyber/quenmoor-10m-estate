      * ==================================================================
      * COPYBOOK : RETP010K - EMEA PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP010K.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(10).
           05  RETP-VESSEL-NAME           PIC X(40).
           05  RETP-STATUS-CODE           PIC X(3).
           05  RETP-UPDATED-TS            PIC X(26).
           05  RETP-EXPIRY-DATE           PIC 9(8).
           05  RETP-EXPIRY-DATE-R REDEFINES RETP-EXPIRY-DATE.
               10  RETP-YYYY  PIC 9(4).
               10  RETP-MM    PIC 99.
               10  RETP-DD    PIC 99.
           05  RETP-QUANTITY              PIC S9(9) COMP.
           05  RETP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETP-COUNTRY-CODE          PIC X(2).
           05  RETP-TREATY-REF            PIC X(12).
           05  RETP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETP-FILLER          PIC X(36).
