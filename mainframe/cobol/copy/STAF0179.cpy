      * ==================================================================
      * COPYBOOK : STAF0179 - APAC FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF0179.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(12).
           05  STAF-STATUS-CODE           PIC X(3).
           05  STAF-CURRENCY-CODE         PIC X(3).
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-VESSEL-NAME           PIC X(40).
           05  STAF-EFFECTIVE-DATE        PIC 9(8).
           05  STAF-EFFECTIVE-DATE-R REDEFINES STAF-EFFECTIVE-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-CREATED-BY            PIC X(12).
           05  STAF-PORT-OF-DISCHARGE     PIC X(5).
           05  STAF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAF-QUANTITY              PIC S9(9) COMP.
           05  STAF-LINE-COUNT            PIC S9(9) COMP.
           05  STAF-PRIORITY              PIC S9(9) COMP.
           05  STAF-FILLER          PIC X(37).
