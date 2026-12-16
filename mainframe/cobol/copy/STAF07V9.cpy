      * ==================================================================
      * COPYBOOK : STAF07V9 - GULF1FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF07V9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-TREATY-REF            PIC X(12).
           05  STAF-CREATED-TS            PIC X(26).
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-EFFECTIVE-DATE        PIC 9(8).
           05  STAF-EFFECTIVE-DATE-R REDEFINES STAF-EFFECTIVE-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-CARGO-CLASS           PIC X(4).
           05  STAF-CREATED-BY            PIC X(12).
           05  STAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-FILLER          PIC X(37).
