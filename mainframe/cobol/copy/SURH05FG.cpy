      * ==================================================================
      * COPYBOOK : SURH05FG - EMEA1HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH05FG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-UPDATED-TS            PIC X(26).
           05  SURH-PRIORITY              PIC S9(9) COMP.
           05  SURH-CANCELLED-FLAG        PIC X.
           05  SURH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURH-BROKER-REF            PIC X(14).
           05  SURH-CURRENCY-CODE         PIC X(3).
           05  SURH-EFFECTIVE-DATE        PIC 9(8).
           05  SURH-EFFECTIVE-DATE-R REDEFINES SURH-EFFECTIVE-DATE.
               10  SURH-YYYY  PIC 9(4).
               10  SURH-MM    PIC 99.
               10  SURH-DD    PIC 99.
           05  SURH-VESSEL-NAME           PIC X(40).
           05  SURH-FILLER          PIC X(20).
