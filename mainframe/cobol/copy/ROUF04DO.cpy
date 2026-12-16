      * ==================================================================
      * COPYBOOK : ROUF04DO - BALTIC FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF04DO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(16).
           05  ROUF-PRIORITY              PIC S9(9) COMP.
           05  ROUF-CONTACT-EMAIL         PIC X(80).
           05  ROUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUF-LIEN-FLAG             PIC X.
           05  ROUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUF-CURRENCY-CODE         PIC X(3).
           05  ROUF-REMARKS               PIC X(120).
           05  ROUF-PERIL-CODE            PIC X(4).
           05  ROUF-VOYAGE-REF            PIC X(16).
           05  ROUF-COUNTRY-CODE          PIC X(2).
           05  ROUF-CREATED-BY            PIC X(12).
           05  ROUF-INSURED-NAME          PIC X(60).
           05  ROUF-FILLER          PIC X(28).
