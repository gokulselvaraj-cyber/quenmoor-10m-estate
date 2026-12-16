      * ==================================================================
      * COPYBOOK : EXCT03ND - GULF TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT03ND.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-VOYAGE-REF            PIC X(16).
           05  EXCT-APPROVED-FLAG         PIC X.
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-FILLER          PIC X(17).
