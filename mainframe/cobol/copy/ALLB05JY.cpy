      * ==================================================================
      * COPYBOOK : ALLB05JY - EMEA1BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB05JY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLB-QUANTITY              PIC S9(9) COMP.
           05  ALLB-PRIORITY              PIC S9(9) COMP.
           05  ALLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLB-LIEN-FLAG             PIC X.
           05  ALLB-LINE-COUNT            PIC S9(9) COMP.
           05  ALLB-VESSEL-NAME           PIC X(40).
           05  ALLB-EFFECTIVE-DATE        PIC 9(8).
           05  ALLB-EFFECTIVE-DATE-R REDEFINES ALLB-EFFECTIVE-DATE.
               10  ALLB-YYYY  PIC 9(4).
               10  ALLB-MM    PIC 99.
               10  ALLB-DD    PIC 99.
           05  ALLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLB-PERIL-CODE            PIC X(4).
           05  ALLB-FILLER          PIC X(38).
