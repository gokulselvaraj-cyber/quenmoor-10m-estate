      * ==================================================================
      * COPYBOOK : BORO07VL - GULF1OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO07VL.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(16).
           05  BORO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORO-VESSEL-NAME           PIC X(40).
           05  BORO-CREATED-BY            PIC X(12).
           05  BORO-STATUS-CODE           PIC X(3).
           05  BORO-INSURED-NAME          PIC X(60).
           05  BORO-REMARKS               PIC X(120).
           05  BORO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORO-FILLER          PIC X(25).
