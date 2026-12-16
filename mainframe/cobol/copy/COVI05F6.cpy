      * ==================================================================
      * COPYBOOK : COVI05F6 - EMEA1INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI05F6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(12).
           05  COVI-VESSEL-NAME           PIC X(40).
           05  COVI-STATUS-CODE           PIC X(3).
           05  COVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVI-QUANTITY              PIC S9(9) COMP.
           05  COVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVI-SURVEYOR-REF          PIC X(12).
           05  COVI-EFFECTIVE-DATE        PIC 9(8).
           05  COVI-EFFECTIVE-DATE-R REDEFINES COVI-EFFECTIVE-DATE.
               10  COVI-YYYY  PIC 9(4).
               10  COVI-MM    PIC 99.
               10  COVI-DD    PIC 99.
           05  COVI-TREATY-REF            PIC X(12).
           05  COVI-FILLER          PIC X(34).
