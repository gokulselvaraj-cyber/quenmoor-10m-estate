      * ==================================================================
      * COPYBOOK : ADJI00MQ - EMEA INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI00MQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-UPDATED-TS            PIC X(26).
           05  ADJI-VOYAGE-REF            PIC X(16).
           05  ADJI-EXPIRY-DATE           PIC 9(8).
           05  ADJI-EXPIRY-DATE-R REDEFINES ADJI-EXPIRY-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-VESSEL-NAME           PIC X(40).
           05  ADJI-LINE-COUNT            PIC S9(9) COMP.
           05  ADJI-PORT-OF-LOADING       PIC X(5).
           05  ADJI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJI-FILLER          PIC X(18).
