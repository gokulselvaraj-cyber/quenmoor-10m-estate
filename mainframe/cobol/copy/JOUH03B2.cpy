      * ==================================================================
      * COPYBOOK : JOUH03B2 - IBERIA HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH03B2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(10).
           05  JOUH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-VOYAGE-REF            PIC X(16).
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-CREATED-BY            PIC X(12).
           05  JOUH-PORT-OF-LOADING       PIC X(5).
           05  JOUH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-BROKER-REF            PIC X(14).
           05  JOUH-CARGO-CLASS           PIC X(4).
           05  JOUH-REMARKS               PIC X(120).
           05  JOUH-EXPIRY-DATE           PIC 9(8).
           05  JOUH-EXPIRY-DATE-R REDEFINES JOUH-EXPIRY-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-FILLER          PIC X(30).
