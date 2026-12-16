      * ==================================================================
      * COPYBOOK : BORB00K9 - EMEA BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB00K9.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(10).
           05  BORB-PERIL-CODE            PIC X(4).
           05  BORB-SURVEYOR-REF          PIC X(12).
           05  BORB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORB-LINE-COUNT            PIC S9(9) COMP.
           05  BORB-VOYAGE-REF            PIC X(16).
           05  BORB-APPROVED-FLAG         PIC X.
           05  BORB-PORT-OF-LOADING       PIC X(5).
           05  BORB-EXPIRY-DATE           PIC 9(8).
           05  BORB-EXPIRY-DATE-R REDEFINES BORB-EXPIRY-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-SETTLEMENT-DATE       PIC 9(8).
           05  BORB-SETTLEMENT-DATE-R REDEFINES BORB-SETTLEMENT-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-UPDATED-TS            PIC X(26).
           05  BORB-FILLER          PIC X(25).
