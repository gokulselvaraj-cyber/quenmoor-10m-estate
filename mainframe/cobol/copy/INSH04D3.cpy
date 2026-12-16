      * ==================================================================
      * COPYBOOK : INSH04D3 - BALTIC HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH04D3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-FILLER          PIC X(31).
