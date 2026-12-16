      * ==================================================================
      * COPYBOOK : ROUH016O - APAC HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH016O.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(10).
           05  ROUH-COUNTRY-CODE          PIC X(2).
           05  ROUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUH-SURVEYOR-REF          PIC X(12).
           05  ROUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUH-UPDATED-TS            PIC X(26).
           05  ROUH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUH-PORT-OF-LOADING       PIC X(5).
           05  ROUH-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUH-FILLER          PIC X(16).
