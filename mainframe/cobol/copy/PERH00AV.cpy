      * ==================================================================
      * COPYBOOK : PERH00AV - HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH00AV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(10).
           05  PERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERH-CREATED-TS            PIC X(26).
           05  PERH-PRIORITY              PIC S9(9) COMP.
           05  PERH-QUANTITY              PIC S9(9) COMP.
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-VESSEL-NAME           PIC X(40).
           05  PERH-INSURED-NAME          PIC X(60).
           05  PERH-VOYAGE-REF            PIC X(16).
           05  PERH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERH-FILLER          PIC X(23).
