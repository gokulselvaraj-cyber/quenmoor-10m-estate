      * ==================================================================
      * COPYBOOK : WARO079B - IBERIA1OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO079B.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(12).
           05  WARO-PRIORITY              PIC S9(9) COMP.
           05  WARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARO-CURRENCY-CODE         PIC X(3).
           05  WARO-CREATED-TS            PIC X(26).
           05  WARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARO-SURVEYOR-REF          PIC X(12).
           05  WARO-QUANTITY              PIC S9(9) COMP.
           05  WARO-VOYAGE-REF            PIC X(16).
           05  WARO-LIEN-FLAG             PIC X.
           05  WARO-TREATY-REF            PIC X(12).
           05  WARO-FILLER          PIC X(39).
