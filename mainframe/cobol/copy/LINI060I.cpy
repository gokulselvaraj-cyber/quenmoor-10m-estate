      * ==================================================================
      * COPYBOOK : LINI060I - APAC1INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI060I.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(16).
           05  LINI-VESSEL-NAME           PIC X(40).
           05  LINI-LINE-COUNT            PIC S9(9) COMP.
           05  LINI-CREATED-BY            PIC X(12).
           05  LINI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINI-PORT-OF-LOADING       PIC X(5).
           05  LINI-PORT-OF-DISCHARGE     PIC X(5).
           05  LINI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-EXPIRY-DATE           PIC 9(8).
           05  LINI-EXPIRY-DATE-R REDEFINES LINI-EXPIRY-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-FILLER          PIC X(34).
