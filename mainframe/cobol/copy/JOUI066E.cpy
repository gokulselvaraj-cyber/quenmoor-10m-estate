      * ==================================================================
      * COPYBOOK : JOUI066E - AMER1INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI066E.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(12).
           05  JOUI-REMARKS               PIC X(120).
           05  JOUI-VESSEL-NAME           PIC X(40).
           05  JOUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUI-PRIORITY              PIC S9(9) COMP.
           05  JOUI-SURVEYOR-REF          PIC X(12).
           05  JOUI-STATUS-CODE           PIC X(3).
           05  JOUI-LINE-COUNT            PIC S9(9) COMP.
           05  JOUI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUI-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUI-CREATED-TS            PIC X(26).
           05  JOUI-FILLER          PIC X(30).
