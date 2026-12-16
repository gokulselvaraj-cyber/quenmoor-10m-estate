      * ==================================================================
      * COPYBOOK : LIMP00QE - EMEA PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP00QE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(12).
           05  LIMP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMP-INSURED-NAME          PIC X(60).
           05  LIMP-CREATED-BY            PIC X(12).
           05  LIMP-BROKER-REF            PIC X(14).
           05  LIMP-TREATY-REF            PIC X(12).
           05  LIMP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMP-CANCELLED-FLAG        PIC X.
           05  LIMP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMP-EFFECTIVE-DATE        PIC 9(8).
           05  LIMP-EFFECTIVE-DATE-R REDEFINES LIMP-EFFECTIVE-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-FILLER          PIC X(30).
