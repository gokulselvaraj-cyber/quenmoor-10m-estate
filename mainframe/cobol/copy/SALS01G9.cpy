      * ==================================================================
      * COPYBOOK : SALS01G9 - APAC STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS01G9.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(16).
           05  SALS-LIEN-FLAG             PIC X.
           05  SALS-VESSEL-NAME           PIC X(40).
           05  SALS-STATUS-CODE           PIC X(3).
           05  SALS-SURVEYOR-REF          PIC X(12).
           05  SALS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALS-FILLER          PIC X(25).
