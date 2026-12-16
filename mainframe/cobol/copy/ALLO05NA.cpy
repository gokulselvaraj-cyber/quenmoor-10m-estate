      * ==================================================================
      * COPYBOOK : ALLO05NA - APAC1OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO05NA.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(16).
           05  ALLO-QUANTITY              PIC S9(9) COMP.
           05  ALLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLO-PORT-OF-LOADING       PIC X(5).
           05  ALLO-BROKER-REF            PIC X(14).
           05  ALLO-VOYAGE-REF            PIC X(16).
           05  ALLO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLO-VESSEL-NAME           PIC X(40).
           05  ALLO-STATUS-CODE           PIC X(3).
           05  ALLO-APPROVED-FLAG         PIC X.
           05  ALLO-SETTLEMENT-DATE       PIC 9(8).
           05  ALLO-SETTLEMENT-DATE-R REDEFINES ALLO-SETTLEMENT-DATE.
               10  ALLO-YYYY  PIC 9(4).
               10  ALLO-MM    PIC 99.
               10  ALLO-DD    PIC 99.
           05  ALLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLO-FILLER          PIC X(38).
