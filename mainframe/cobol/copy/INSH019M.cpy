      * ==================================================================
      * COPYBOOK : INSH019M - APAC HULL INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH019M.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSPECTION-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-FILLER          PIC X(26).
