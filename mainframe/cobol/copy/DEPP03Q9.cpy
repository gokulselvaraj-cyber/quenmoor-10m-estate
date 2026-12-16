      * ==================================================================
      * COPYBOOK : DEPP03Q9 - GULF PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP03Q9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(12).
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-REMARKS               PIC X(120).
           05  DEPP-VESSEL-NAME           PIC X(40).
           05  DEPP-UPDATED-TS            PIC X(26).
           05  DEPP-SETTLEMENT-DATE       PIC 9(8).
           05  DEPP-SETTLEMENT-DATE-R REDEFINES DEPP-SETTLEMENT-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-PERIL-CODE            PIC X(4).
           05  DEPP-CONTACT-EMAIL         PIC X(80).
           05  DEPP-FILLER          PIC X(25).
