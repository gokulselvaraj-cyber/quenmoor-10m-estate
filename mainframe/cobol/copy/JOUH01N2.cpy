      * ==================================================================
      * COPYBOOK : JOUH01N2 - APAC HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH01N2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(16).
           05  JOUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUH-PORT-OF-LOADING       PIC X(5).
           05  JOUH-BROKER-REF            PIC X(14).
           05  JOUH-VOYAGE-REF            PIC X(16).
           05  JOUH-QUANTITY              PIC S9(9) COMP.
           05  JOUH-CREATED-TS            PIC X(26).
           05  JOUH-CREATED-BY            PIC X(12).
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-FILLER          PIC X(30).
