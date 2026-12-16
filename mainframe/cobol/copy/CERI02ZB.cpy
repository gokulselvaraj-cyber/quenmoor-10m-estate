      * ==================================================================
      * COPYBOOK : CERI02ZB - IBERIA INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI02ZB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(10).
           05  CERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERI-EFFECTIVE-DATE        PIC 9(8).
           05  CERI-EFFECTIVE-DATE-R REDEFINES CERI-EFFECTIVE-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERI-CONTACT-EMAIL         PIC X(80).
           05  CERI-PORT-OF-LOADING       PIC X(5).
           05  CERI-STATUS-CODE           PIC X(3).
           05  CERI-FILLER          PIC X(39).
