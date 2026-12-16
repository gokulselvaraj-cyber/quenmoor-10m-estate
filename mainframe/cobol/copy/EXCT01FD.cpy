      * ==================================================================
      * COPYBOOK : EXCT01FD - APAC TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT01FD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-SETTLEMENT-DATE       PIC 9(8).
           05  EXCT-SETTLEMENT-DATE-R REDEFINES EXCT-SETTLEMENT-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCT-PRIORITY              PIC S9(9) COMP.
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-EXPIRY-DATE           PIC 9(8).
           05  EXCT-EXPIRY-DATE-R REDEFINES EXCT-EXPIRY-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-FILLER          PIC X(17).
