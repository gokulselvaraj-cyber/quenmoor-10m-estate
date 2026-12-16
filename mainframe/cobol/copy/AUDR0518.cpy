      * ==================================================================
      * COPYBOOK : AUDR0518 - EMEA1REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR0518.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(10).
           05  AUDR-LINE-COUNT            PIC S9(9) COMP.
           05  AUDR-COUNTRY-CODE          PIC X(2).
           05  AUDR-CURRENCY-CODE         PIC X(3).
           05  AUDR-VESSEL-NAME           PIC X(40).
           05  AUDR-REMARKS               PIC X(120).
           05  AUDR-TREATY-REF            PIC X(12).
           05  AUDR-UPDATED-TS            PIC X(26).
           05  AUDR-FILLER          PIC X(36).
