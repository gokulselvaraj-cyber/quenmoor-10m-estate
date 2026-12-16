      * ==================================================================
      * COPYBOOK : SURH01JG - APAC HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH01JG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(10).
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-INSURED-NAME          PIC X(60).
           05  SURH-LINE-COUNT            PIC S9(9) COMP.
           05  SURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURH-PORT-OF-LOADING       PIC X(5).
           05  SURH-VOYAGE-REF            PIC X(16).
           05  SURH-BROKER-REF            PIC X(14).
           05  SURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURH-UPDATED-TS            PIC X(26).
           05  SURH-FILLER          PIC X(20).
