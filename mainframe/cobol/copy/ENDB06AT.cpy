      * ==================================================================
      * COPYBOOK : ENDB06AT - AMER1BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB06AT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(12).
           05  ENDB-QUANTITY              PIC S9(9) COMP.
           05  ENDB-LINE-COUNT            PIC S9(9) COMP.
           05  ENDB-INSURED-NAME          PIC X(60).
           05  ENDB-SURVEYOR-REF          PIC X(12).
           05  ENDB-CREATED-TS            PIC X(26).
           05  ENDB-CREATED-BY            PIC X(12).
           05  ENDB-REMARKS               PIC X(120).
           05  ENDB-STATUS-CODE           PIC X(3).
           05  ENDB-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDB-FILLER          PIC X(21).
