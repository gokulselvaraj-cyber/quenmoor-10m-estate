      * ==================================================================
      * COPYBOOK : CERI01BB - APAC INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI01BB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(12).
           05  CERI-EFFECTIVE-DATE        PIC 9(8).
           05  CERI-EFFECTIVE-DATE-R REDEFINES CERI-EFFECTIVE-DATE.
               10  CERI-YYYY  PIC 9(4).
               10  CERI-MM    PIC 99.
               10  CERI-DD    PIC 99.
           05  CERI-LINE-COUNT            PIC S9(9) COMP.
           05  CERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERI-CANCELLED-FLAG        PIC X.
           05  CERI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERI-TREATY-REF            PIC X(12).
           05  CERI-PORT-OF-DISCHARGE     PIC X(5).
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERI-FILLER          PIC X(39).
