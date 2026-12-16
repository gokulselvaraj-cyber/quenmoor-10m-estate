      * ==================================================================
      * COPYBOOK : CERI04NB - LEVANT INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI04NB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(10).
           05  CERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERI-VOYAGE-REF            PIC X(16).
           05  CERI-PORT-OF-LOADING       PIC X(5).
           05  CERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERI-CONTACT-EMAIL         PIC X(80).
           05  CERI-EXPIRY-DATE           PIC 9(8).
           05  CERI-EXPIRY-DATE-R REDEFINES CERI-EXPIRY-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-TREATY-REF            PIC X(12).
           05  CERI-FILLER          PIC X(39).
