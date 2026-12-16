      * ==================================================================
      * COPYBOOK : JOUS0542 - EMEA1STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS0542.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(12).
           05  JOUS-QUANTITY              PIC S9(9) COMP.
           05  JOUS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-BROKER-REF            PIC X(14).
           05  JOUS-CURRENCY-CODE         PIC X(3).
           05  JOUS-SURVEYOR-REF          PIC X(12).
           05  JOUS-REMARKS               PIC X(120).
           05  JOUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUS-PERIL-CODE            PIC X(4).
           05  JOUS-PRIORITY              PIC S9(9) COMP.
           05  JOUS-FILLER          PIC X(18).
