      * ==================================================================
      * COPYBOOK : ROUI04M0 - LEVANT INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI04M0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(10).
           05  ROUI-PERIL-CODE            PIC X(4).
           05  ROUI-LINE-COUNT            PIC S9(9) COMP.
           05  ROUI-TREATY-REF            PIC X(12).
           05  ROUI-COUNTRY-CODE          PIC X(2).
           05  ROUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUI-PRIORITY              PIC S9(9) COMP.
           05  ROUI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUI-CREATED-TS            PIC X(26).
           05  ROUI-QUANTITY              PIC S9(9) COMP.
           05  ROUI-FILLER          PIC X(16).
