      * ==================================================================
      * COPYBOOK : CLAF07ZI - GULF1FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF07ZI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(16).
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAF-SURVEYOR-REF          PIC X(12).
           05  CLAF-COUNTRY-CODE          PIC X(2).
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-CURRENCY-CODE         PIC X(3).
           05  CLAF-LIEN-FLAG             PIC X.
           05  CLAF-FILLER          PIC X(22).
