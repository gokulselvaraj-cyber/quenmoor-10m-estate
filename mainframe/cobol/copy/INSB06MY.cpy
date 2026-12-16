      * ==================================================================
      * COPYBOOK : INSB06MY - AMER1BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB06MY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-PORT-OF-LOADING       PIC X(5).
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-FILLER          PIC X(26).
