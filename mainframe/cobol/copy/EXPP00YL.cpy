      * ==================================================================
      * COPYBOOK : EXPP00YL - EMEA PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP00YL.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(16).
           05  EXPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPP-COUNTRY-CODE          PIC X(2).
           05  EXPP-SETTLEMENT-DATE       PIC 9(8).
           05  EXPP-SETTLEMENT-DATE-R REDEFINES EXPP-SETTLEMENT-DATE.
               10  EXPP-YYYY  PIC 9(4).
               10  EXPP-MM    PIC 99.
               10  EXPP-DD    PIC 99.
           05  EXPP-STATUS-CODE           PIC X(3).
           05  EXPP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPP-LIEN-FLAG             PIC X.
           05  EXPP-EXPIRY-DATE           PIC 9(8).
           05  EXPP-EXPIRY-DATE-R REDEFINES EXPP-EXPIRY-DATE.
               10  EXPP-YYYY  PIC 9(4).
               10  EXPP-MM    PIC 99.
               10  EXPP-DD    PIC 99.
           05  EXPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPP-FILLER          PIC X(37).
