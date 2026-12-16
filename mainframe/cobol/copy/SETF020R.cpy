      * ==================================================================
      * COPYBOOK : SETF020R - AMER FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF020R.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(12).
           05  SETF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETF-BROKER-REF            PIC X(14).
           05  SETF-PRIORITY              PIC S9(9) COMP.
           05  SETF-VESSEL-NAME           PIC X(40).
           05  SETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETF-COUNTRY-CODE          PIC X(2).
           05  SETF-SURVEYOR-REF          PIC X(12).
           05  SETF-EXPIRY-DATE           PIC 9(8).
           05  SETF-EXPIRY-DATE-R REDEFINES SETF-EXPIRY-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETF-CURRENCY-CODE         PIC X(3).
           05  SETF-QUANTITY              PIC S9(9) COMP.
           05  SETF-SETTLEMENT-DATE       PIC 9(8).
           05  SETF-SETTLEMENT-DATE-R REDEFINES SETF-SETTLEMENT-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-FILLER          PIC X(19).
