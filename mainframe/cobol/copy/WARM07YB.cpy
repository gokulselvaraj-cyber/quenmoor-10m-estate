      * ==================================================================
      * COPYBOOK : WARM07YB - GULF1MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM07YB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(10).
           05  WARM-TREATY-REF            PIC X(12).
           05  WARM-LINE-COUNT            PIC S9(9) COMP.
           05  WARM-STATUS-CODE           PIC X(3).
           05  WARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARM-BROKER-REF            PIC X(14).
           05  WARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-PRIORITY              PIC S9(9) COMP.
           05  WARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARM-EFFECTIVE-DATE        PIC 9(8).
           05  WARM-EFFECTIVE-DATE-R REDEFINES WARM-EFFECTIVE-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-REMARKS               PIC X(120).
           05  WARM-FILLER          PIC X(27).
