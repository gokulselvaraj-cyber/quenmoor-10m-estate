      * ==================================================================
      * COPYBOOK : QUOB00VQ - EMEA BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB00VQ.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(10).
           05  QUOB-STATUS-CODE           PIC X(3).
           05  QUOB-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOB-UPDATED-TS            PIC X(26).
           05  QUOB-PERIL-CODE            PIC X(4).
           05  QUOB-INSURED-NAME          PIC X(60).
           05  QUOB-COUNTRY-CODE          PIC X(2).
           05  QUOB-FILLER          PIC X(30).
