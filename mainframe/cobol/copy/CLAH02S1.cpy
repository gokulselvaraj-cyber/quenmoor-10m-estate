      * ==================================================================
      * COPYBOOK : CLAH02S1 - IBERIA HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH02S1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(10).
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAH-INSURED-NAME          PIC X(60).
           05  CLAH-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAH-COUNTRY-CODE          PIC X(2).
           05  CLAH-EXPIRY-DATE           PIC 9(8).
           05  CLAH-EXPIRY-DATE-R REDEFINES CLAH-EXPIRY-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-STATUS-CODE           PIC X(3).
           05  CLAH-CARGO-CLASS           PIC X(4).
           05  CLAH-FILLER          PIC X(17).
