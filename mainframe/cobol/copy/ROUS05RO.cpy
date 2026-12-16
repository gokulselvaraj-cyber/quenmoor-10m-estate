      * ==================================================================
      * COPYBOOK : ROUS05RO - APAC1STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS05RO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(12).
           05  ROUS-STATUS-CODE           PIC X(3).
           05  ROUS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUS-PORT-OF-LOADING       PIC X(5).
           05  ROUS-VESSEL-NAME           PIC X(40).
           05  ROUS-CURRENCY-CODE         PIC X(3).
           05  ROUS-CARGO-CLASS           PIC X(4).
           05  ROUS-PERIL-CODE            PIC X(4).
           05  ROUS-FILLER          PIC X(28).
