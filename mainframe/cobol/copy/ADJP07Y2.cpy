      * ==================================================================
      * COPYBOOK : ADJP07Y2 - GULF1PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP07Y2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(10).
           05  ADJP-CREATED-TS            PIC X(26).
           05  ADJP-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJP-SURVEYOR-REF          PIC X(12).
           05  ADJP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJP-PERIL-CODE            PIC X(4).
           05  ADJP-LINE-COUNT            PIC S9(9) COMP.
           05  ADJP-UPDATED-TS            PIC X(26).
           05  ADJP-FILLER          PIC X(18).
