      * ==================================================================
      * COPYBOOK : TRER07S8 - GULF1REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER07S8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(12).
           05  TRER-VOYAGE-REF            PIC X(16).
           05  TRER-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRER-SETTLEMENT-DATE       PIC 9(8).
           05  TRER-SETTLEMENT-DATE-R REDEFINES TRER-SETTLEMENT-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-LINE-COUNT            PIC S9(9) COMP.
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-EFFECTIVE-DATE        PIC 9(8).
           05  TRER-EFFECTIVE-DATE-R REDEFINES TRER-EFFECTIVE-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-STATUS-CODE           PIC X(3).
           05  TRER-FILLER          PIC X(24).
