      * ==================================================================
      * COPYBOOK : ACCP05WY - APAC1PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP05WY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(12).
           05  ACCP-VESSEL-NAME           PIC X(40).
           05  ACCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCP-CANCELLED-FLAG        PIC X.
           05  ACCP-EFFECTIVE-DATE        PIC 9(8).
           05  ACCP-EFFECTIVE-DATE-R REDEFINES ACCP-EFFECTIVE-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-REMARKS               PIC X(120).
           05  ACCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCP-EXPIRY-DATE           PIC 9(8).
           05  ACCP-EXPIRY-DATE-R REDEFINES ACCP-EXPIRY-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-SURVEYOR-REF          PIC X(12).
           05  ACCP-UPDATED-TS            PIC X(26).
           05  ACCP-BROKER-REF            PIC X(14).
           05  ACCP-TREATY-REF            PIC X(12).
           05  ACCP-FILLER          PIC X(26).
