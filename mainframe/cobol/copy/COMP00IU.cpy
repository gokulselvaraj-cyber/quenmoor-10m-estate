      * ==================================================================
      * COPYBOOK : COMP00IU - PROJECT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMP00IU.
           05  COMP-REC-TYPE        PIC X(2).
           05  COMP-COMMISSION-NO         PIC X(12).
           05  COMP-PROJECT-REF           PIC X(12).
           05  COMP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMP-CREATED-TS            PIC X(26).
           05  COMP-LIEN-FLAG             PIC X.
           05  COMP-QUANTITY              PIC S9(9) COMP.
           05  COMP-SURVEYOR-REF          PIC X(12).
           05  COMP-SETTLEMENT-DATE       PIC 9(8).
           05  COMP-SETTLEMENT-DATE-R REDEFINES COMP-SETTLEMENT-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-EFFECTIVE-DATE        PIC 9(8).
           05  COMP-EFFECTIVE-DATE-R REDEFINES COMP-EFFECTIVE-DATE.
               10  COMP-YYYY  PIC 9(4).
               10  COMP-MM    PIC 99.
               10  COMP-DD    PIC 99.
           05  COMP-FILLER          PIC X(22).
