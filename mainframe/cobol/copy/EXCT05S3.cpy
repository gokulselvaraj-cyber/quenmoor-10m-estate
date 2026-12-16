      * ==================================================================
      * COPYBOOK : EXCT05S3 - APAC1TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT05S3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-UPDATED-TS            PIC X(26).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-PERIL-CODE            PIC X(4).
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-FILLER          PIC X(19).
