      * ==================================================================
      * COPYBOOK : RESP0897 - GULF1PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP0897.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(12).
           05  RESP-CONTACT-EMAIL         PIC X(80).
           05  RESP-PORT-OF-LOADING       PIC X(5).
           05  RESP-QUANTITY              PIC S9(9) COMP.
           05  RESP-BROKER-REF            PIC X(14).
           05  RESP-EFFECTIVE-DATE        PIC 9(8).
           05  RESP-EFFECTIVE-DATE-R REDEFINES RESP-EFFECTIVE-DATE.
               10  RESP-YYYY  PIC 9(4).
               10  RESP-MM    PIC 99.
               10  RESP-DD    PIC 99.
           05  RESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESP-CREATED-BY            PIC X(12).
           05  RESP-PORT-OF-DISCHARGE     PIC X(5).
           05  RESP-FILLER          PIC X(35).
