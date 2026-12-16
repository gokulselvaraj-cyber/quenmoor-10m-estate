      * ==================================================================
      * COPYBOOK : EXCB036P - IBERIA BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB036P.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-PERIL-CODE            PIC X(4).
           05  EXCB-VOYAGE-REF            PIC X(16).
           05  EXCB-STATUS-CODE           PIC X(3).
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-CURRENCY-CODE         PIC X(3).
           05  EXCB-REMARKS               PIC X(120).
           05  EXCB-SURVEYOR-REF          PIC X(12).
           05  EXCB-VESSEL-NAME           PIC X(40).
           05  EXCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-LINE-COUNT            PIC S9(9) COMP.
           05  EXCB-FILLER          PIC X(17).
