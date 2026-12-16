      * ==================================================================
      * COPYBOOK : ALLS00VM - EMEA STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS00VM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(10).
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-PRIORITY              PIC S9(9) COMP.
           05  ALLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLS-REMARKS               PIC X(120).
           05  ALLS-CONTACT-EMAIL         PIC X(80).
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-EXPIRY-DATE           PIC 9(8).
           05  ALLS-EXPIRY-DATE-R REDEFINES ALLS-EXPIRY-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-EFFECTIVE-DATE        PIC 9(8).
           05  ALLS-EFFECTIVE-DATE-R REDEFINES ALLS-EFFECTIVE-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-INSURED-NAME          PIC X(60).
           05  ALLS-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLS-LINE-COUNT            PIC S9(9) COMP.
           05  ALLS-FILLER          PIC X(26).
