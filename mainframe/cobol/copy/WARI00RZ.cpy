      * ==================================================================
      * COPYBOOK : WARI00RZ - EMEA INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI00RZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(16).
           05  WARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARI-VESSEL-NAME           PIC X(40).
           05  WARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-CURRENCY-CODE         PIC X(3).
           05  WARI-STATUS-CODE           PIC X(3).
           05  WARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-SETTLEMENT-DATE       PIC 9(8).
           05  WARI-SETTLEMENT-DATE-R REDEFINES WARI-SETTLEMENT-DATE.
               10  WARI-YYYY  PIC 9(4).
               10  WARI-MM    PIC 99.
               10  WARI-DD    PIC 99.
           05  WARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARI-VOYAGE-REF            PIC X(16).
           05  WARI-PRIORITY              PIC S9(9) COMP.
           05  WARI-FILLER          PIC X(39).
