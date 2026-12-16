      * ==================================================================
      * COPYBOOK : CARL01LK - APAC LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL01LK.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(16).
           05  CARL-INSURED-NAME          PIC X(60).
           05  CARL-PRIORITY              PIC S9(9) COMP.
           05  CARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARL-REMARKS               PIC X(120).
           05  CARL-PERIL-CODE            PIC X(4).
           05  CARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARL-TREATY-REF            PIC X(12).
           05  CARL-CARGO-CLASS           PIC X(4).
           05  CARL-SURVEYOR-REF          PIC X(12).
           05  CARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-LIEN-FLAG             PIC X.
           05  CARL-FILLER          PIC X(24).
