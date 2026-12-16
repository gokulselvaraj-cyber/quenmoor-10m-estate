      * ==================================================================
      * COPYBOOK : DEPS06GL - AMER1STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS06GL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(16).
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPS-APPROVED-FLAG         PIC X.
           05  DEPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPS-CREATED-BY            PIC X(12).
           05  DEPS-LINE-COUNT            PIC S9(9) COMP.
           05  DEPS-VOYAGE-REF            PIC X(16).
           05  DEPS-FILLER          PIC X(37).
