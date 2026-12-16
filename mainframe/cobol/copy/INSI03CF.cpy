      * ==================================================================
      * COPYBOOK : INSI03CF - GULF INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI03CF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-BROKER-REF            PIC X(14).
           05  INSI-FILLER          PIC X(31).
