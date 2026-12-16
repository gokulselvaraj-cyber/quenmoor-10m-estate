      * ==================================================================
      * COPYBOOK : ROUS03JO - GULF STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS03JO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(12).
           05  ROUS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUS-LINE-COUNT            PIC S9(9) COMP.
           05  ROUS-CANCELLED-FLAG        PIC X.
           05  ROUS-CURRENCY-CODE         PIC X(3).
           05  ROUS-UPDATED-TS            PIC X(26).
           05  ROUS-PRIORITY              PIC S9(9) COMP.
           05  ROUS-FILLER          PIC X(28).
