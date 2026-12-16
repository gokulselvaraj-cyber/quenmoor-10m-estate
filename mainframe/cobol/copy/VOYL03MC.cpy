      * ==================================================================
      * COPYBOOK : VOYL03MC - GULF LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL03MC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(12).
           05  VOYL-PRIORITY              PIC S9(9) COMP.
           05  VOYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYL-CURRENCY-CODE         PIC X(3).
           05  VOYL-VESSEL-NAME           PIC X(40).
           05  VOYL-PORT-OF-LOADING       PIC X(5).
           05  VOYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYL-TREATY-REF            PIC X(12).
           05  VOYL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYL-EFFECTIVE-DATE        PIC 9(8).
           05  VOYL-EFFECTIVE-DATE-R REDEFINES VOYL-EFFECTIVE-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-FILLER          PIC X(28).
