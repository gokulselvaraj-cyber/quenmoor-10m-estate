      * ==================================================================
      * COPYBOOK : ADJH06NE - AMER1HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH06NE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(16).
           05  ADJH-SETTLEMENT-DATE       PIC 9(8).
           05  ADJH-SETTLEMENT-DATE-R REDEFINES ADJH-SETTLEMENT-DATE.
               10  ADJH-YYYY  PIC 9(4).
               10  ADJH-MM    PIC 99.
               10  ADJH-DD    PIC 99.
           05  ADJH-CREATED-TS            PIC X(26).
           05  ADJH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJH-LINE-COUNT            PIC S9(9) COMP.
           05  ADJH-STATUS-CODE           PIC X(3).
           05  ADJH-REMARKS               PIC X(120).
           05  ADJH-FILLER          PIC X(18).
