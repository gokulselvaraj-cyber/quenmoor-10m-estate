      * ==================================================================
      * COPYBOOK : INSP00NR - EMEA PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP00NR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-CREATED-BY            PIC X(12).
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-PORT-OF-DISCHARGE     PIC X(5).
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-CURRENCY-CODE         PIC X(3).
           05  INSP-FILLER          PIC X(31).
