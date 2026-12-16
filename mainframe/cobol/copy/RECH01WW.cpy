      * ==================================================================
      * COPYBOOK : RECH01WW - AMER HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH01WW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-REMARKS               PIC X(120).
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-FILLER          PIC X(24).
