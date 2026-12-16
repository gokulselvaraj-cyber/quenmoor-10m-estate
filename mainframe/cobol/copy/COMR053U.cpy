      * ==================================================================
      * COPYBOOK : COMR053U - EMEA1REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR053U.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(16).
           05  COMR-QUANTITY              PIC S9(9) COMP.
           05  COMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMR-CREATED-BY            PIC X(12).
           05  COMR-TREATY-REF            PIC X(12).
           05  COMR-SETTLEMENT-DATE       PIC 9(8).
           05  COMR-SETTLEMENT-DATE-R REDEFINES COMR-SETTLEMENT-DATE.
               10  COMR-YYYY  PIC 9(4).
               10  COMR-MM    PIC 99.
               10  COMR-DD    PIC 99.
           05  COMR-SURVEYOR-REF          PIC X(12).
           05  COMR-PORT-OF-DISCHARGE     PIC X(5).
           05  COMR-LINE-COUNT            PIC S9(9) COMP.
           05  COMR-FILLER          PIC X(34).
