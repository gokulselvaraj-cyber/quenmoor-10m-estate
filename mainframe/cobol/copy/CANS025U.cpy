      * ==================================================================
      * COPYBOOK : CANS025U - AMER STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS025U.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(16).
           05  CANS-VOYAGE-REF            PIC X(16).
           05  CANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANS-PORT-OF-LOADING       PIC X(5).
           05  CANS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANS-APPROVED-FLAG         PIC X.
           05  CANS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANS-REMARKS               PIC X(120).
           05  CANS-EFFECTIVE-DATE        PIC 9(8).
           05  CANS-EFFECTIVE-DATE-R REDEFINES CANS-EFFECTIVE-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-VESSEL-NAME           PIC X(40).
           05  CANS-PERIL-CODE            PIC X(4).
           05  CANS-PRIORITY              PIC S9(9) COMP.
           05  CANS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANS-FILLER          PIC X(34).
