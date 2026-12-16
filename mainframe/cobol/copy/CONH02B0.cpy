      * ==================================================================
      * COPYBOOK : CONH02B0 - NORDIC HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH02B0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-INSURED-NAME          PIC X(60).
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONH-EXPIRY-DATE           PIC 9(8).
           05  CONH-EXPIRY-DATE-R REDEFINES CONH-EXPIRY-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-FILLER          PIC X(28).
