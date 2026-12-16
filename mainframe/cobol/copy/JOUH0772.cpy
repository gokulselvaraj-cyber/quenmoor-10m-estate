      * ==================================================================
      * COPYBOOK : JOUH0772 - NORDIC1HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH0772.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(12).
           05  JOUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-PORT-OF-LOADING       PIC X(5).
           05  JOUH-QUANTITY              PIC S9(9) COMP.
           05  JOUH-LIEN-FLAG             PIC X.
           05  JOUH-BROKER-REF            PIC X(14).
           05  JOUH-EFFECTIVE-DATE        PIC 9(8).
           05  JOUH-EFFECTIVE-DATE-R REDEFINES JOUH-EFFECTIVE-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-PRIORITY              PIC S9(9) COMP.
           05  JOUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUH-FILLER          PIC X(30).
