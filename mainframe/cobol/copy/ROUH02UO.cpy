      * ==================================================================
      * COPYBOOK : ROUH02UO - IBERIA HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH02UO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(12).
           05  ROUH-CREATED-BY            PIC X(12).
           05  ROUH-VOYAGE-REF            PIC X(16).
           05  ROUH-PORT-OF-LOADING       PIC X(5).
           05  ROUH-INSURED-NAME          PIC X(60).
           05  ROUH-CREATED-TS            PIC X(26).
           05  ROUH-COUNTRY-CODE          PIC X(2).
           05  ROUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUH-LIEN-FLAG             PIC X.
           05  ROUH-PRIORITY              PIC S9(9) COMP.
           05  ROUH-FILLER          PIC X(16).
