      * ==================================================================
      * COPYBOOK : JOUH0132 - EMEA HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH0132.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(16).
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUH-LINE-COUNT            PIC S9(9) COMP.
           05  JOUH-REMARKS               PIC X(120).
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUH-STATUS-CODE           PIC X(3).
           05  JOUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-PERIL-CODE            PIC X(4).
           05  JOUH-FILLER          PIC X(30).
