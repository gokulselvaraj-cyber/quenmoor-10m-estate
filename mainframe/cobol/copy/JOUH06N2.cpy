      * ==================================================================
      * COPYBOOK : JOUH06N2 - AMER1HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH06N2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(16).
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-SURVEYOR-REF          PIC X(12).
           05  JOUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-REMARKS               PIC X(120).
           05  JOUH-SETTLEMENT-DATE       PIC 9(8).
           05  JOUH-SETTLEMENT-DATE-R REDEFINES JOUH-SETTLEMENT-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-PRIORITY              PIC S9(9) COMP.
           05  JOUH-CREATED-TS            PIC X(26).
           05  JOUH-FILLER          PIC X(30).
