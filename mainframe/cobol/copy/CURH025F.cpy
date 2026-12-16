      * ==================================================================
      * COPYBOOK : CURH025F - AMER HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH025F.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(12).
           05  CURH-APPROVED-FLAG         PIC X.
           05  CURH-REMARKS               PIC X(120).
           05  CURH-QUANTITY              PIC S9(9) COMP.
           05  CURH-INSURED-NAME          PIC X(60).
           05  CURH-CREATED-TS            PIC X(26).
           05  CURH-LIEN-FLAG             PIC X.
           05  CURH-TREATY-REF            PIC X(12).
           05  CURH-SURVEYOR-REF          PIC X(12).
           05  CURH-UPDATED-TS            PIC X(26).
           05  CURH-FILLER          PIC X(19).
