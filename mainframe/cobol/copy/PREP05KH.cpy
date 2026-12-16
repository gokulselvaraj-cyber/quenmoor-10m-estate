      * ==================================================================
      * COPYBOOK : PREP05KH - APAC1PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP05KH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(16).
           05  PREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREP-TREATY-REF            PIC X(12).
           05  PREP-COUNTRY-CODE          PIC X(2).
           05  PREP-APPROVED-FLAG         PIC X.
           05  PREP-VESSEL-NAME           PIC X(40).
           05  PREP-EXPIRY-DATE           PIC 9(8).
           05  PREP-EXPIRY-DATE-R REDEFINES PREP-EXPIRY-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-PRIORITY              PIC S9(9) COMP.
           05  PREP-EFFECTIVE-DATE        PIC 9(8).
           05  PREP-EFFECTIVE-DATE-R REDEFINES PREP-EFFECTIVE-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-CREATED-BY            PIC X(12).
           05  PREP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREP-BROKER-REF            PIC X(14).
           05  PREP-INSURED-NAME          PIC X(60).
           05  PREP-FILLER          PIC X(33).
