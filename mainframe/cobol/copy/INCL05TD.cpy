      * ==================================================================
      * COPYBOOK : INCL05TD - APAC1LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL05TD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(12).
           05  INCL-STATUS-CODE           PIC X(3).
           05  INCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCL-LINE-COUNT            PIC S9(9) COMP.
           05  INCL-VOYAGE-REF            PIC X(16).
           05  INCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCL-BROKER-REF            PIC X(14).
           05  INCL-PERIL-CODE            PIC X(4).
           05  INCL-VESSEL-NAME           PIC X(40).
           05  INCL-FILLER          PIC X(17).
