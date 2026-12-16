      * ==================================================================
      * COPYBOOK : JOUF0862 - GULF1FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF0862.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(16).
           05  JOUF-PRIORITY              PIC S9(9) COMP.
           05  JOUF-TREATY-REF            PIC X(12).
           05  JOUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-SURVEYOR-REF          PIC X(12).
           05  JOUF-PERIL-CODE            PIC X(4).
           05  JOUF-CREATED-TS            PIC X(26).
           05  JOUF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUF-APPROVED-FLAG         PIC X.
           05  JOUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUF-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUF-FILLER          PIC X(18).
