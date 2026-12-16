      * ==================================================================
      * COPYBOOK : EXCP06SR - NORDIC1PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP06SR.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCP-REMARKS               PIC X(120).
           05  EXCP-SETTLEMENT-DATE       PIC 9(8).
           05  EXCP-SETTLEMENT-DATE-R REDEFINES EXCP-SETTLEMENT-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-PORT-OF-LOADING       PIC X(5).
           05  EXCP-EFFECTIVE-DATE        PIC 9(8).
           05  EXCP-EFFECTIVE-DATE-R REDEFINES EXCP-EFFECTIVE-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-FILLER          PIC X(19).
