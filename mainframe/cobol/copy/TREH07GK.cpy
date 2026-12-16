      * ==================================================================
      * COPYBOOK : TREH07GK - IBERIA1HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH07GK.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(12).
           05  TREH-UPDATED-TS            PIC X(26).
           05  TREH-STATUS-CODE           PIC X(3).
           05  TREH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREH-LINE-COUNT            PIC S9(9) COMP.
           05  TREH-EFFECTIVE-DATE        PIC 9(8).
           05  TREH-EFFECTIVE-DATE-R REDEFINES TREH-EFFECTIVE-DATE.
               10  TREH-YYYY  PIC 9(4).
               10  TREH-MM    PIC 99.
               10  TREH-DD    PIC 99.
           05  TREH-VESSEL-NAME           PIC X(40).
           05  TREH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREH-FILLER          PIC X(36).
