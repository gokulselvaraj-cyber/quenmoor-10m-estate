      * ==================================================================
      * COPYBOOK : PERH06YV - NORDIC1HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH06YV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(10).
           05  PERH-CREATED-TS            PIC X(26).
           05  PERH-COUNTRY-CODE          PIC X(2).
           05  PERH-PORT-OF-LOADING       PIC X(5).
           05  PERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERH-PORT-OF-DISCHARGE     PIC X(5).
           05  PERH-SURVEYOR-REF          PIC X(12).
           05  PERH-STATUS-CODE           PIC X(3).
           05  PERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERH-CARGO-CLASS           PIC X(4).
           05  PERH-CANCELLED-FLAG        PIC X.
           05  PERH-FILLER          PIC X(23).
