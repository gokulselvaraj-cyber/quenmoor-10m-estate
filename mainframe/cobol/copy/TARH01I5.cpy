      * ==================================================================
      * COPYBOOK : TARH01I5 - APAC HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH01I5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-UPDATED-TS            PIC X(26).
           05  TARH-CREATED-TS            PIC X(26).
           05  TARH-CREATED-BY            PIC X(12).
           05  TARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARH-LINE-COUNT            PIC S9(9) COMP.
           05  TARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARH-LIEN-FLAG             PIC X.
           05  TARH-PORT-OF-DISCHARGE     PIC X(5).
           05  TARH-PORT-OF-LOADING       PIC X(5).
           05  TARH-REMARKS               PIC X(120).
           05  TARH-STATUS-CODE           PIC X(3).
           05  TARH-INSURED-NAME          PIC X(60).
           05  TARH-FILLER          PIC X(21).
