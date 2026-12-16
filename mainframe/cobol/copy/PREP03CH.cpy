      * ==================================================================
      * COPYBOOK : PREP03CH - GULF PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP03CH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-COUNTRY-CODE          PIC X(2).
           05  PREP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREP-REMARKS               PIC X(120).
           05  PREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREP-CREATED-TS            PIC X(26).
           05  PREP-LINE-COUNT            PIC S9(9) COMP.
           05  PREP-VESSEL-NAME           PIC X(40).
           05  PREP-FILLER          PIC X(33).
