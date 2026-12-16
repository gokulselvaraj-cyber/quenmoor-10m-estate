      * ==================================================================
      * COPYBOOK : BORT074X - NORDIC1TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT074X.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(10).
           05  BORT-PORT-OF-LOADING       PIC X(5).
           05  BORT-VOYAGE-REF            PIC X(16).
           05  BORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORT-SURVEYOR-REF          PIC X(12).
           05  BORT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORT-EFFECTIVE-DATE        PIC 9(8).
           05  BORT-EFFECTIVE-DATE-R REDEFINES BORT-EFFECTIVE-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-VESSEL-NAME           PIC X(40).
           05  BORT-FILLER          PIC X(25).
