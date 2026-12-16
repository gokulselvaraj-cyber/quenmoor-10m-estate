      * ==================================================================
      * COPYBOOK : ACCH01AA - APAC HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH01AA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-TREATY-REF            PIC X(12).
           05  ACCH-LIEN-FLAG             PIC X.
           05  ACCH-UPDATED-TS            PIC X(26).
           05  ACCH-VOYAGE-REF            PIC X(16).
           05  ACCH-REMARKS               PIC X(120).
           05  ACCH-CREATED-TS            PIC X(26).
           05  ACCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCH-STATUS-CODE           PIC X(3).
           05  ACCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCH-APPROVED-FLAG         PIC X.
           05  ACCH-FILLER          PIC X(26).
