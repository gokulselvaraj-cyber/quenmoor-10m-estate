      * ==================================================================
      * COPYBOOK : SETP040F - BALTIC PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP040F.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(10).
           05  SETP-VESSEL-NAME           PIC X(40).
           05  SETP-PRIORITY              PIC S9(9) COMP.
           05  SETP-APPROVED-FLAG         PIC X.
           05  SETP-CARGO-CLASS           PIC X(4).
           05  SETP-SETTLEMENT-DATE       PIC 9(8).
           05  SETP-SETTLEMENT-DATE-R REDEFINES SETP-SETTLEMENT-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-SURVEYOR-REF          PIC X(12).
           05  SETP-CANCELLED-FLAG        PIC X.
           05  SETP-CURRENCY-CODE         PIC X(3).
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-CONTACT-EMAIL         PIC X(80).
           05  SETP-PORT-OF-LOADING       PIC X(5).
           05  SETP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-FILLER          PIC X(31).
