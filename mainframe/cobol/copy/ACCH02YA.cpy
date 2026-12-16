      * ==================================================================
      * COPYBOOK : ACCH02YA - IBERIA HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH02YA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(16).
           05  ACCH-APPROVED-FLAG         PIC X.
           05  ACCH-PRIORITY              PIC S9(9) COMP.
           05  ACCH-EXPIRY-DATE           PIC 9(8).
           05  ACCH-EXPIRY-DATE-R REDEFINES ACCH-EXPIRY-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-TREATY-REF            PIC X(12).
           05  ACCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCH-CANCELLED-FLAG        PIC X.
           05  ACCH-STATUS-CODE           PIC X(3).
           05  ACCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCH-FILLER          PIC X(26).
