      * ==================================================================
      * COPYBOOK : CLAL064U - AMER1LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL064U.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(12).
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-UPDATED-TS            PIC X(26).
           05  CLAL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAL-REMARKS               PIC X(120).
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-CONTACT-EMAIL         PIC X(80).
           05  CLAL-FILLER          PIC X(22).
