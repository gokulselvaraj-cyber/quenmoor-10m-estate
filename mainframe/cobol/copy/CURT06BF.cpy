      * ==================================================================
      * COPYBOOK : CURT06BF - AMER1TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT06BF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(16).
           05  CURT-CONTACT-EMAIL         PIC X(80).
           05  CURT-VESSEL-NAME           PIC X(40).
           05  CURT-QUANTITY              PIC S9(9) COMP.
           05  CURT-CURRENCY-CODE         PIC X(3).
           05  CURT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURT-CREATED-TS            PIC X(26).
           05  CURT-CANCELLED-FLAG        PIC X.
           05  CURT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURT-FILLER          PIC X(19).
