      * ==================================================================
      * COPYBOOK : COMI037I - IBERIA INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI037I.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-EFFECTIVE-DATE        PIC 9(8).
           05  COMI-EFFECTIVE-DATE-R REDEFINES COMI-EFFECTIVE-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMI-CREATED-BY            PIC X(12).
           05  COMI-CARGO-CLASS           PIC X(4).
           05  COMI-EXPIRY-DATE           PIC 9(8).
           05  COMI-EXPIRY-DATE-R REDEFINES COMI-EXPIRY-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-VESSEL-NAME           PIC X(40).
           05  COMI-VOYAGE-REF            PIC X(16).
           05  COMI-TREATY-REF            PIC X(12).
           05  COMI-FILLER          PIC X(22).
