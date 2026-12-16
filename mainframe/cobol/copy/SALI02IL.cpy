      * ==================================================================
      * COPYBOOK : SALI02IL - NORDIC INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI02IL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(16).
           05  SALI-UPDATED-TS            PIC X(26).
           05  SALI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALI-QUANTITY              PIC S9(9) COMP.
           05  SALI-LINE-COUNT            PIC S9(9) COMP.
           05  SALI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALI-VOYAGE-REF            PIC X(16).
           05  SALI-VESSEL-NAME           PIC X(40).
           05  SALI-FILLER          PIC X(37).
