      * ==================================================================
      * COPYBOOK : STAF04J9 - LEVANT FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF04J9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(16).
           05  STAF-CREATED-BY            PIC X(12).
           05  STAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-QUANTITY              PIC S9(9) COMP.
           05  STAF-LIEN-FLAG             PIC X.
           05  STAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAF-EFFECTIVE-DATE        PIC 9(8).
           05  STAF-EFFECTIVE-DATE-R REDEFINES STAF-EFFECTIVE-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-TREATY-REF            PIC X(12).
           05  STAF-REMARKS               PIC X(120).
           05  STAF-CURRENCY-CODE         PIC X(3).
           05  STAF-FILLER          PIC X(37).
