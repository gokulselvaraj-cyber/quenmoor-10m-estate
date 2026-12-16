      * ==================================================================
      * COPYBOOK : STAF0679 - AMER1FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF0679.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(16).
           05  STAF-LIEN-FLAG             PIC X.
           05  STAF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAF-LINE-COUNT            PIC S9(9) COMP.
           05  STAF-REMARKS               PIC X(120).
           05  STAF-INSURED-NAME          PIC X(60).
           05  STAF-EXPIRY-DATE           PIC 9(8).
           05  STAF-EXPIRY-DATE-R REDEFINES STAF-EXPIRY-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-TREATY-REF            PIC X(12).
           05  STAF-BROKER-REF            PIC X(14).
           05  STAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-FILLER          PIC X(37).
