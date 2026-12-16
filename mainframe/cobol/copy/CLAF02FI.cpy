      * ==================================================================
      * COPYBOOK : CLAF02FI - NORDIC FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF02FI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-BROKER-REF            PIC X(14).
           05  CLAF-EFFECTIVE-DATE        PIC 9(8).
           05  CLAF-EFFECTIVE-DATE-R REDEFINES CLAF-EFFECTIVE-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAF-COUNTRY-CODE          PIC X(2).
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-LINE-COUNT            PIC S9(9) COMP.
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-FILLER          PIC X(22).
