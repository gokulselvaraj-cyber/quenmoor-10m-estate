      * ==================================================================
      * COPYBOOK : RESP0117 - EMEA PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP0117.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(10).
           05  RESP-CONTACT-EMAIL         PIC X(80).
           05  RESP-TREATY-REF            PIC X(12).
           05  RESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESP-INSURED-NAME          PIC X(60).
           05  RESP-REMARKS               PIC X(120).
           05  RESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESP-PERIL-CODE            PIC X(4).
           05  RESP-SURVEYOR-REF          PIC X(12).
           05  RESP-EXPIRY-DATE           PIC 9(8).
           05  RESP-EXPIRY-DATE-R REDEFINES RESP-EXPIRY-DATE.
               10  RESP-YYYY  PIC 9(4).
               10  RESP-MM    PIC 99.
               10  RESP-DD    PIC 99.
           05  RESP-FILLER          PIC X(35).
