      * ==================================================================
      * COPYBOOK : QUOP0192 - APAC PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP0192.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(16).
           05  QUOP-QUANTITY              PIC S9(9) COMP.
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-EFFECTIVE-DATE        PIC 9(8).
           05  QUOP-EFFECTIVE-DATE-R REDEFINES QUOP-EFFECTIVE-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-VOYAGE-REF            PIC X(16).
           05  QUOP-PORT-OF-LOADING       PIC X(5).
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-CONTACT-EMAIL         PIC X(80).
           05  QUOP-FILLER          PIC X(30).
