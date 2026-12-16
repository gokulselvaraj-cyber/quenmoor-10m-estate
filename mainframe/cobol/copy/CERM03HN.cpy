      * ==================================================================
      * COPYBOOK : CERM03HN - GULF MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM03HN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(12).
           05  CERM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-VESSEL-NAME           PIC X(40).
           05  CERM-CREATED-TS            PIC X(26).
           05  CERM-SURVEYOR-REF          PIC X(12).
           05  CERM-CONTACT-EMAIL         PIC X(80).
           05  CERM-QUANTITY              PIC S9(9) COMP.
           05  CERM-PERIL-CODE            PIC X(4).
           05  CERM-CARGO-CLASS           PIC X(4).
           05  CERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERM-CANCELLED-FLAG        PIC X.
           05  CERM-EFFECTIVE-DATE        PIC 9(8).
           05  CERM-EFFECTIVE-DATE-R REDEFINES CERM-EFFECTIVE-DATE.
               10  CERM-YYYY  PIC 9(4).
               10  CERM-MM    PIC 99.
               10  CERM-DD    PIC 99.
           05  CERM-FILLER          PIC X(27).
