      * ==================================================================
      * COPYBOOK : JOUB04SE - LEVANT BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB04SE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(16).
           05  JOUB-EXPIRY-DATE           PIC 9(8).
           05  JOUB-EXPIRY-DATE-R REDEFINES JOUB-EXPIRY-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUB-COUNTRY-CODE          PIC X(2).
           05  JOUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUB-LINE-COUNT            PIC S9(9) COMP.
           05  JOUB-CREATED-TS            PIC X(26).
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-STATUS-CODE           PIC X(3).
           05  JOUB-UPDATED-TS            PIC X(26).
           05  JOUB-FILLER          PIC X(30).
