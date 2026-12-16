      * ==================================================================
      * COPYBOOK : ADJH04ZE - LEVANT HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH04ZE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(10).
           05  ADJH-REMARKS               PIC X(120).
           05  ADJH-CANCELLED-FLAG        PIC X.
           05  ADJH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJH-UPDATED-TS            PIC X(26).
           05  ADJH-TREATY-REF            PIC X(12).
           05  ADJH-EXPIRY-DATE           PIC 9(8).
           05  ADJH-EXPIRY-DATE-R REDEFINES ADJH-EXPIRY-DATE.
               10  ADJH-YYYY  PIC 9(4).
               10  ADJH-MM    PIC 99.
               10  ADJH-DD    PIC 99.
           05  ADJH-SURVEYOR-REF          PIC X(12).
           05  ADJH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJH-FILLER          PIC X(18).
