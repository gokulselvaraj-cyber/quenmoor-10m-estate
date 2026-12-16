      * ==================================================================
      * COPYBOOK : INSH03S4 - GULF HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH03S4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-EXPIRY-DATE           PIC 9(8).
           05  INSH-EXPIRY-DATE-R REDEFINES INSH-EXPIRY-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-FILLER          PIC X(20).
