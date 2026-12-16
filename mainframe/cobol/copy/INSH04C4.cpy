      * ==================================================================
      * COPYBOOK : INSH04C4 - BALTIC HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH04C4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-SETTLEMENT-DATE       PIC 9(8).
           05  INSH-SETTLEMENT-DATE-R REDEFINES INSH-SETTLEMENT-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-FILLER          PIC X(20).
