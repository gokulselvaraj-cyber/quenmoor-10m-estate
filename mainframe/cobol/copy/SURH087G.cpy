      * ==================================================================
      * COPYBOOK : SURH087G - GULF1HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH087G.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-EXPIRY-DATE           PIC 9(8).
           05  SURH-EXPIRY-DATE-R REDEFINES SURH-EXPIRY-DATE.
               10  SURH-YYYY  PIC 9(4).
               10  SURH-MM    PIC 99.
               10  SURH-DD    PIC 99.
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURH-CURRENCY-CODE         PIC X(3).
           05  SURH-PORT-OF-DISCHARGE     PIC X(5).
           05  SURH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURH-CREATED-BY            PIC X(12).
           05  SURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURH-FILLER          PIC X(20).
