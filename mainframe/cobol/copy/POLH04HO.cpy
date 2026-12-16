      * ==================================================================
      * COPYBOOK : POLH04HO - LEVANT HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH04HO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(16).
           05  POLH-REMARKS               PIC X(120).
           05  POLH-STATUS-CODE           PIC X(3).
           05  POLH-CREATED-BY            PIC X(12).
           05  POLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLH-EFFECTIVE-DATE        PIC 9(8).
           05  POLH-EFFECTIVE-DATE-R REDEFINES POLH-EFFECTIVE-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-QUANTITY              PIC S9(9) COMP.
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-CREATED-TS            PIC X(26).
           05  POLH-PORT-OF-DISCHARGE     PIC X(5).
           05  POLH-FILLER          PIC X(28).
