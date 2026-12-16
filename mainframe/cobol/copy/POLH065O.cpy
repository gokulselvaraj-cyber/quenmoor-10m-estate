      * ==================================================================
      * COPYBOOK : POLH065O - AMER1HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH065O.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(10).
           05  POLH-VOYAGE-REF            PIC X(16).
           05  POLH-PRIORITY              PIC S9(9) COMP.
           05  POLH-CREATED-BY            PIC X(12).
           05  POLH-PORT-OF-DISCHARGE     PIC X(5).
           05  POLH-COUNTRY-CODE          PIC X(2).
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLH-LINE-COUNT            PIC S9(9) COMP.
           05  POLH-STATUS-CODE           PIC X(3).
           05  POLH-CREATED-TS            PIC X(26).
           05  POLH-FILLER          PIC X(28).
