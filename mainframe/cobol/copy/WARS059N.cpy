      * ==================================================================
      * COPYBOOK : WARS059N - EMEA1STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS059N.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-CANCELLED-FLAG        PIC X.
           05  WARS-STATUS-CODE           PIC X(3).
           05  WARS-PORT-OF-LOADING       PIC X(5).
           05  WARS-PRIORITY              PIC S9(9) COMP.
           05  WARS-SETTLEMENT-DATE       PIC 9(8).
           05  WARS-SETTLEMENT-DATE-R REDEFINES WARS-SETTLEMENT-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARS-LINE-COUNT            PIC S9(9) COMP.
           05  WARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARS-FILLER          PIC X(27).
