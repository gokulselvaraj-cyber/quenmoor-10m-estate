      * ==================================================================
      * COPYBOOK : SETT04NR - LEVANT TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT04NR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETT-PORT-OF-LOADING       PIC X(5).
           05  SETT-QUANTITY              PIC S9(9) COMP.
           05  SETT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETT-CURRENCY-CODE         PIC X(3).
           05  SETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETT-STATUS-CODE           PIC X(3).
           05  SETT-PORT-OF-DISCHARGE     PIC X(5).
           05  SETT-COUNTRY-CODE          PIC X(2).
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-PERIL-CODE            PIC X(4).
           05  SETT-FILLER          PIC X(31).
