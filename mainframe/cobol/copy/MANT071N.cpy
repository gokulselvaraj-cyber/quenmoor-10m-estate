      * ==================================================================
      * COPYBOOK : MANT071N - NORDIC1TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT071N.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-TREATY-REF            PIC X(12).
           05  MANT-CREATED-BY            PIC X(12).
           05  MANT-SURVEYOR-REF          PIC X(12).
           05  MANT-APPROVED-FLAG         PIC X.
           05  MANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANT-QUANTITY              PIC S9(9) COMP.
           05  MANT-CONTACT-EMAIL         PIC X(80).
           05  MANT-CREATED-TS            PIC X(26).
           05  MANT-UPDATED-TS            PIC X(26).
           05  MANT-VESSEL-NAME           PIC X(40).
           05  MANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANT-FILLER          PIC X(27).
