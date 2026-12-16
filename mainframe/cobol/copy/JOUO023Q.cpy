      * ==================================================================
      * COPYBOOK : JOUO023Q - AMER OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO023Q.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(12).
           05  JOUO-PORT-OF-LOADING       PIC X(5).
           05  JOUO-COUNTRY-CODE          PIC X(2).
           05  JOUO-VOYAGE-REF            PIC X(16).
           05  JOUO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUO-LINE-COUNT            PIC S9(9) COMP.
           05  JOUO-INSURED-NAME          PIC X(60).
           05  JOUO-UPDATED-TS            PIC X(26).
           05  JOUO-PRIORITY              PIC S9(9) COMP.
           05  JOUO-APPROVED-FLAG         PIC X.
           05  JOUO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUO-FILLER          PIC X(30).
