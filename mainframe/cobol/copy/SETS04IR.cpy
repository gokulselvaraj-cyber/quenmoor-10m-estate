      * ==================================================================
      * COPYBOOK : SETS04IR - LEVANT STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS04IR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(16).
           05  SETS-VOYAGE-REF            PIC X(16).
           05  SETS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETS-LIEN-FLAG             PIC X.
           05  SETS-EXPIRY-DATE           PIC 9(8).
           05  SETS-EXPIRY-DATE-R REDEFINES SETS-EXPIRY-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-PERIL-CODE            PIC X(4).
           05  SETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETS-CONTACT-EMAIL         PIC X(80).
           05  SETS-CREATED-TS            PIC X(26).
           05  SETS-SETTLEMENT-DATE       PIC 9(8).
           05  SETS-SETTLEMENT-DATE-R REDEFINES SETS-SETTLEMENT-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETS-PORT-OF-LOADING       PIC X(5).
           05  SETS-FILLER          PIC X(19).
