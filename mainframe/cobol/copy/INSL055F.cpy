      * ==================================================================
      * COPYBOOK : INSL055F - EMEA1LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL055F.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-FILLER          PIC X(19).
