      * ==================================================================
      * COPYBOOK : SLIF01DT - APAC FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF01DT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(16).
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-INSURED-NAME          PIC X(60).
           05  SLIF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-COUNTRY-CODE          PIC X(2).
           05  SLIF-SURVEYOR-REF          PIC X(12).
           05  SLIF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIF-STATUS-CODE           PIC X(3).
           05  SLIF-FILLER          PIC X(33).
