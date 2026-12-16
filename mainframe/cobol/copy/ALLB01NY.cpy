      * ==================================================================
      * COPYBOOK : ALLB01NY - APAC BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB01NY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(10).
           05  ALLB-INSURED-NAME          PIC X(60).
           05  ALLB-VOYAGE-REF            PIC X(16).
           05  ALLB-LINE-COUNT            PIC S9(9) COMP.
           05  ALLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLB-REMARKS               PIC X(120).
           05  ALLB-CREATED-BY            PIC X(12).
           05  ALLB-FILLER          PIC X(38).
