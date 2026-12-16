      * ==================================================================
      * COPYBOOK : ROUH03YO - BALTIC HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH03YO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(12).
           05  ROUH-INSURED-NAME          PIC X(60).
           05  ROUH-CANCELLED-FLAG        PIC X.
           05  ROUH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUH-STATUS-CODE           PIC X(3).
           05  ROUH-CARGO-CLASS           PIC X(4).
           05  ROUH-REMARKS               PIC X(120).
           05  ROUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUH-COUNTRY-CODE          PIC X(2).
           05  ROUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUH-FILLER          PIC X(16).
