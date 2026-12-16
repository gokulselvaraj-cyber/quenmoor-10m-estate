      * ==================================================================
      * COPYBOOK : PORH01MQ - APAC HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH01MQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(12).
           05  PORH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORH-BROKER-REF            PIC X(14).
           05  PORH-PERIL-CODE            PIC X(4).
           05  PORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORH-LINE-COUNT            PIC S9(9) COMP.
           05  PORH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORH-UPDATED-TS            PIC X(26).
           05  PORH-VESSEL-NAME           PIC X(40).
           05  PORH-CONTACT-EMAIL         PIC X(80).
           05  PORH-QUANTITY              PIC S9(9) COMP.
           05  PORH-PORT-OF-LOADING       PIC X(5).
           05  PORH-FILLER          PIC X(18).
