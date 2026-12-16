      * ==================================================================
      * COPYBOOK : WARS00TN - EMEA STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS00TN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(16).
           05  WARS-COUNTRY-CODE          PIC X(2).
           05  WARS-CURRENCY-CODE         PIC X(3).
           05  WARS-CREATED-BY            PIC X(12).
           05  WARS-INSURED-NAME          PIC X(60).
           05  WARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-LINE-COUNT            PIC S9(9) COMP.
           05  WARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARS-STATUS-CODE           PIC X(3).
           05  WARS-PORT-OF-DISCHARGE     PIC X(5).
           05  WARS-QUANTITY              PIC S9(9) COMP.
           05  WARS-APPROVED-FLAG         PIC X.
           05  WARS-FILLER          PIC X(27).
