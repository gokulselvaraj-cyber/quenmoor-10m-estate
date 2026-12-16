      * ==================================================================
      * COPYBOOK : EXCH05I3 - EMEA1HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH05I3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCH-PRIORITY              PIC S9(9) COMP.
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-VOYAGE-REF            PIC X(16).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
