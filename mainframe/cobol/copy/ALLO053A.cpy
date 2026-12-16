      * ==================================================================
      * COPYBOOK : ALLO053A - EMEA1OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO053A.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(16).
           05  ALLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLO-STATUS-CODE           PIC X(3).
           05  ALLO-PERIL-CODE            PIC X(4).
           05  ALLO-REMARKS               PIC X(120).
           05  ALLO-SETTLEMENT-DATE       PIC 9(8).
           05  ALLO-SETTLEMENT-DATE-R REDEFINES ALLO-SETTLEMENT-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-VOYAGE-REF            PIC X(16).
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-CONTACT-EMAIL         PIC X(80).
           05  ALLO-CREATED-BY            PIC X(12).
           05  ALLO-APPROVED-FLAG         PIC X.
           05  ALLO-LINE-COUNT            PIC S9(9) COMP.
           05  ALLO-FILLER          PIC X(38).
