      * ==================================================================
      * COPYBOOK : EXCT02JD - NORDIC TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT02JD.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCT-APPROVED-FLAG         PIC X.
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-CANCELLED-FLAG        PIC X.
           05  EXCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-FILLER          PIC X(17).
