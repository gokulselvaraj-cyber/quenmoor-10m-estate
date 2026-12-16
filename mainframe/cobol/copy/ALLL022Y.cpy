      * ==================================================================
      * COPYBOOK : ALLL022Y - AMER LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL022Y.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(16).
           05  ALLL-VESSEL-NAME           PIC X(40).
           05  ALLL-CREATED-TS            PIC X(26).
           05  ALLL-STATUS-CODE           PIC X(3).
           05  ALLL-SURVEYOR-REF          PIC X(12).
           05  ALLL-QUANTITY              PIC S9(9) COMP.
           05  ALLL-PORT-OF-LOADING       PIC X(5).
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-APPROVED-FLAG         PIC X.
           05  ALLL-EFFECTIVE-DATE        PIC 9(8).
           05  ALLL-EFFECTIVE-DATE-R REDEFINES ALLL-EFFECTIVE-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-BROKER-REF            PIC X(14).
           05  ALLL-SETTLEMENT-DATE       PIC 9(8).
           05  ALLL-SETTLEMENT-DATE-R REDEFINES ALLL-SETTLEMENT-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-FILLER          PIC X(26).
