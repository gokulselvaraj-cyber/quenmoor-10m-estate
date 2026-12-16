      * ==================================================================
      * COPYBOOK : MANH05NN - APAC1HULL MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANH05NN.
           05  MANH-REC-TYPE        PIC X(2).
           05  MANH-MANIFEST-NO           PIC X(12).
           05  MANH-HULL-REF              PIC X(16).
           05  MANH-CREATED-BY            PIC X(12).
           05  MANH-PRIORITY              PIC S9(9) COMP.
           05  MANH-VESSEL-NAME           PIC X(40).
           05  MANH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANH-PORT-OF-LOADING       PIC X(5).
           05  MANH-CURRENCY-CODE         PIC X(3).
           05  MANH-STATUS-CODE           PIC X(3).
           05  MANH-APPROVED-FLAG         PIC X.
           05  MANH-SETTLEMENT-DATE       PIC 9(8).
           05  MANH-SETTLEMENT-DATE-R REDEFINES MANH-SETTLEMENT-DATE.
               10  MANH-YYYY  PIC 9(4).
               10  MANH-MM    PIC 99.
               10  MANH-DD    PIC 99.
           05  MANH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANH-FILLER          PIC X(27).
