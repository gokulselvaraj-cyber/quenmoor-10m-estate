      * ==================================================================
      * COPYBOOK : EXCS06AD - AMER1STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS06AD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-TREATY-REF            PIC X(12).
           05  EXCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-STATUS-CODE           PIC X(3).
           05  EXCS-UPDATED-TS            PIC X(26).
           05  EXCS-FILLER          PIC X(29).
