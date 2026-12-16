      * ==================================================================
      * COPYBOOK : BINI07RS - IBERIA1INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI07RS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(12).
           05  BINI-PORT-OF-LOADING       PIC X(5).
           05  BINI-SURVEYOR-REF          PIC X(12).
           05  BINI-VESSEL-NAME           PIC X(40).
           05  BINI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINI-COUNTRY-CODE          PIC X(2).
           05  BINI-BROKER-REF            PIC X(14).
           05  BINI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINI-UPDATED-TS            PIC X(26).
           05  BINI-PERIL-CODE            PIC X(4).
           05  BINI-LINE-COUNT            PIC S9(9) COMP.
           05  BINI-FILLER          PIC X(32).
