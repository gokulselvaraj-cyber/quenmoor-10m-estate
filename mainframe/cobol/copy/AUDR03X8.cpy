      * ==================================================================
      * COPYBOOK : AUDR03X8 - BALTIC REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR03X8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(12).
           05  AUDR-VESSEL-NAME           PIC X(40).
           05  AUDR-TREATY-REF            PIC X(12).
           05  AUDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDR-SETTLEMENT-DATE       PIC 9(8).
           05  AUDR-SETTLEMENT-DATE-R REDEFINES AUDR-SETTLEMENT-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-INSURED-NAME          PIC X(60).
           05  AUDR-LINE-COUNT            PIC S9(9) COMP.
           05  AUDR-COUNTRY-CODE          PIC X(2).
           05  AUDR-CREATED-TS            PIC X(26).
           05  AUDR-LIEN-FLAG             PIC X.
           05  AUDR-FILLER          PIC X(36).
