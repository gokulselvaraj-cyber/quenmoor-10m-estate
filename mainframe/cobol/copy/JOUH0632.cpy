      * ==================================================================
      * COPYBOOK : JOUH0632 - APAC1HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH0632.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(12).
           05  JOUH-LIEN-FLAG             PIC X.
           05  JOUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-PRIORITY              PIC S9(9) COMP.
           05  JOUH-APPROVED-FLAG         PIC X.
           05  JOUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUH-VOYAGE-REF            PIC X(16).
           05  JOUH-CURRENCY-CODE         PIC X(3).
           05  JOUH-FILLER          PIC X(30).
