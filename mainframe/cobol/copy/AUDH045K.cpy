      * ==================================================================
      * COPYBOOK : AUDH045K - BALTIC HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH045K.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(10).
           05  AUDH-UPDATED-TS            PIC X(26).
           05  AUDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDH-BROKER-REF            PIC X(14).
           05  AUDH-CANCELLED-FLAG        PIC X.
           05  AUDH-STATUS-CODE           PIC X(3).
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-EFFECTIVE-DATE        PIC 9(8).
           05  AUDH-EFFECTIVE-DATE-R REDEFINES AUDH-EFFECTIVE-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-LINE-COUNT            PIC S9(9) COMP.
           05  AUDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDH-FILLER          PIC X(24).
