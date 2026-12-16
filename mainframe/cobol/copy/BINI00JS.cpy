      * ==================================================================
      * COPYBOOK : BINI00JS - INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI00JS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(12).
           05  BINI-VESSEL-NAME           PIC X(40).
           05  BINI-PRIORITY              PIC S9(9) COMP.
           05  BINI-PERIL-CODE            PIC X(4).
           05  BINI-APPROVED-FLAG         PIC X.
           05  BINI-COUNTRY-CODE          PIC X(2).
           05  BINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINI-SURVEYOR-REF          PIC X(12).
           05  BINI-FILLER          PIC X(32).
