      * ==================================================================
      * COPYBOOK : AUDM02J8 - NORDIC MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM02J8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(10).
           05  AUDM-INSURED-NAME          PIC X(60).
           05  AUDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDM-LINE-COUNT            PIC S9(9) COMP.
           05  AUDM-PRIORITY              PIC S9(9) COMP.
           05  AUDM-UPDATED-TS            PIC X(26).
           05  AUDM-PERIL-CODE            PIC X(4).
           05  AUDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
