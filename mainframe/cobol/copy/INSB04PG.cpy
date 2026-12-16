      * ==================================================================
      * COPYBOOK : INSB04PG - LEVANT BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB04PG.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSB-PORT-OF-LOADING       PIC X(5).
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-VESSEL-NAME           PIC X(40).
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-FILLER          PIC X(20).
