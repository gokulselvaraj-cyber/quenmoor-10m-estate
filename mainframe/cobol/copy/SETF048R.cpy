      * ==================================================================
      * COPYBOOK : SETF048R - BALTIC FLEET SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETF048R.
           05  SETF-REC-TYPE        PIC X(2).
           05  SETF-SETTLEMENT-NO         PIC X(12).
           05  SETF-FLEET-REF             PIC X(16).
           05  SETF-TREATY-REF            PIC X(12).
           05  SETF-CONTACT-EMAIL         PIC X(80).
           05  SETF-VOYAGE-REF            PIC X(16).
           05  SETF-CANCELLED-FLAG        PIC X.
           05  SETF-SURVEYOR-REF          PIC X(12).
           05  SETF-CREATED-TS            PIC X(26).
           05  SETF-QUANTITY              PIC S9(9) COMP.
           05  SETF-REMARKS               PIC X(120).
           05  SETF-EFFECTIVE-DATE        PIC 9(8).
           05  SETF-EFFECTIVE-DATE-R REDEFINES SETF-EFFECTIVE-DATE.
               10  SETF-YYYY  PIC 9(4).
               10  SETF-MM    PIC 99.
               10  SETF-DD    PIC 99.
           05  SETF-COUNTRY-CODE          PIC X(2).
           05  SETF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETF-CARGO-CLASS           PIC X(4).
           05  SETF-FILLER          PIC X(19).
