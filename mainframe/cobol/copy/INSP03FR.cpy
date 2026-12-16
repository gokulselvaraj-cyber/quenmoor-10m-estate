      * ==================================================================
      * COPYBOOK : INSP03FR - GULF PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP03FR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-CURRENCY-CODE         PIC X(3).
           05  INSP-CANCELLED-FLAG        PIC X.
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-REMARKS               PIC X(120).
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(31).
