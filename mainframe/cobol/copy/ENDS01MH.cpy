      * ==================================================================
      * COPYBOOK : ENDS01MH - APAC STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS01MH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(10).
           05  ENDS-CARGO-CLASS           PIC X(4).
           05  ENDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-SETTLEMENT-DATE       PIC 9(8).
           05  ENDS-SETTLEMENT-DATE-R REDEFINES ENDS-SETTLEMENT-DATE.
               10  ENDS-YYYY  PIC 9(4).
               10  ENDS-MM    PIC 99.
               10  ENDS-DD    PIC 99.
           05  ENDS-APPROVED-FLAG         PIC X.
           05  ENDS-STATUS-CODE           PIC X(3).
           05  ENDS-CONTACT-EMAIL         PIC X(80).
           05  ENDS-BROKER-REF            PIC X(14).
           05  ENDS-CURRENCY-CODE         PIC X(3).
           05  ENDS-FILLER          PIC X(33).
