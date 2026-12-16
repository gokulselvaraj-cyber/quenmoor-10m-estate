      * ==================================================================
      * COPYBOOK : SURH00ZG - EMEA HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH00ZG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-INSURED-NAME          PIC X(60).
           05  SURH-CREATED-TS            PIC X(26).
           05  SURH-APPROVED-FLAG         PIC X.
           05  SURH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURH-COUNTRY-CODE          PIC X(2).
           05  SURH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURH-PRIORITY              PIC S9(9) COMP.
           05  SURH-QUANTITY              PIC S9(9) COMP.
           05  SURH-EXPIRY-DATE           PIC 9(8).
           05  SURH-EXPIRY-DATE-R REDEFINES SURH-EXPIRY-DATE.
               10  SURH-YYYY  PIC 9(4).
               10  SURH-MM    PIC 99.
               10  SURH-DD    PIC 99.
           05  SURH-VESSEL-NAME           PIC X(40).
           05  SURH-FILLER          PIC X(20).
