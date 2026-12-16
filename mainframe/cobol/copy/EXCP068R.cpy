      * ==================================================================
      * COPYBOOK : EXCP068R - AMER1PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP068R.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(10).
           05  EXCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCP-PERIL-CODE            PIC X(4).
           05  EXCP-BROKER-REF            PIC X(14).
           05  EXCP-CONTACT-EMAIL         PIC X(80).
           05  EXCP-CARGO-CLASS           PIC X(4).
           05  EXCP-EFFECTIVE-DATE        PIC 9(8).
           05  EXCP-EFFECTIVE-DATE-R REDEFINES EXCP-EFFECTIVE-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-VESSEL-NAME           PIC X(40).
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-CREATED-BY            PIC X(12).
           05  EXCP-APPROVED-FLAG         PIC X.
           05  EXCP-PRIORITY              PIC S9(9) COMP.
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-FILLER          PIC X(19).
