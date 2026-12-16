      * ==================================================================
      * COPYBOOK : SALM030X - IBERIA MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM030X.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(12).
           05  SALM-TREATY-REF            PIC X(12).
           05  SALM-VOYAGE-REF            PIC X(16).
           05  SALM-LINE-COUNT            PIC S9(9) COMP.
           05  SALM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALM-VESSEL-NAME           PIC X(40).
           05  SALM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALM-PERIL-CODE            PIC X(4).
           05  SALM-CURRENCY-CODE         PIC X(3).
           05  SALM-UPDATED-TS            PIC X(26).
           05  SALM-APPROVED-FLAG         PIC X.
           05  SALM-BROKER-REF            PIC X(14).
           05  SALM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALM-FILLER          PIC X(25).
