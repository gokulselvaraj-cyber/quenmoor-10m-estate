      * ==================================================================
      * COPYBOOK : RECP033N - IBERIA PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP033N.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(10).
           05  RECP-LINE-COUNT            PIC S9(9) COMP.
           05  RECP-EFFECTIVE-DATE        PIC 9(8).
           05  RECP-EFFECTIVE-DATE-R REDEFINES RECP-EFFECTIVE-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-PORT-OF-DISCHARGE     PIC X(5).
           05  RECP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-COUNTRY-CODE          PIC X(2).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-PORT-OF-LOADING       PIC X(5).
           05  RECP-CONTACT-EMAIL         PIC X(80).
           05  RECP-CREATED-TS            PIC X(26).
           05  RECP-FILLER          PIC X(27).
