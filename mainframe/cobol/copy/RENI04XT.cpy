      * ==================================================================
      * COPYBOOK : RENI04XT - LEVANT INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI04XT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(12).
           05  RENI-LINE-COUNT            PIC S9(9) COMP.
           05  RENI-SETTLEMENT-DATE       PIC 9(8).
           05  RENI-SETTLEMENT-DATE-R REDEFINES RENI-SETTLEMENT-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-CREATED-BY            PIC X(12).
           05  RENI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-REMARKS               PIC X(120).
           05  RENI-PRIORITY              PIC S9(9) COMP.
           05  RENI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENI-FILLER          PIC X(33).
