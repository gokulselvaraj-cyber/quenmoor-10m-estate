      * ==================================================================
      * COPYBOOK : LIMC03U2 - GULF CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC03U2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(16).
           05  LIMC-LIEN-FLAG             PIC X.
           05  LIMC-SURVEYOR-REF          PIC X(12).
           05  LIMC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMC-EFFECTIVE-DATE        PIC 9(8).
           05  LIMC-EFFECTIVE-DATE-R REDEFINES LIMC-EFFECTIVE-DATE.
               10  LIMC-YYYY  PIC 9(4).
               10  LIMC-MM    PIC 99.
               10  LIMC-DD    PIC 99.
           05  LIMC-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMC-TREATY-REF            PIC X(12).
           05  LIMC-FILLER          PIC X(18).
